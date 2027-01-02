#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"
#include "message_cursor.h"

static __inline void SetCoreMenu(LCORE *self, const char *menuPtr, int state)
{
    int reload = 0;
    self->m_questCheckPending = 1;
    self->m_state = state;
    if (menuPtr)
    {
        strcpy(self->m_menuName, menuPtr);
        strcpy(self->m_subName, g_defaultSubName);
        if (!_strcmpi(self->m_menuName, g_menuCinema))
        {
            self->m_forceInterfaceReload = 1;
            self->m_cinemaMenu = 1;
            self->m_cinemaMenuReady = reload;
        }
    }
}

static __inline int FindScript(LCORE *core, const char *fileName)
{
    for (int i = 0; i < core->m_scriptCount; ++i)
    {
        if (!_strcmpi(core->m_scripts[i]->m_fileName, fileName))
            return i;
    }
    return -1;
}

static __inline void ProcessStoryPacket(LCORE *self, const char *scriptPath)
{
    int index;
    char name[256];
    wsprintfA(name, "%s.ql", scriptPath);
    index = FindScript(self, name);
    self->AdvanceStoryLine(index);
}

static __inline void UpdateLoading(LCORE *self)
{
    DWORD startTime;
    RECT targetRect;
    RECT boundsRect;
    DWORD interval;
    LONG rightEdge;
    startTime = GetTickCount();
    interval = startTime - (DWORD)g_lastLoadingTick;
    if (interval >= 0x1E)
    {
        g_lastLoadingTick = (int)startTime;
        g_loadingFrame++;
        if (g_loadingFrame >= CORE_LOADING_TEXTURE_COUNT)
            g_loadingFrame = 0;
        self->m_renderer->GetSpriteRect(g_loadingTextures[g_loadingFrame], &boundsRect);
        rightEdge = boundsRect.right;
        targetRect.left = boundsRect.left;
        targetRect.top = boundsRect.top;
        targetRect.right = rightEdge;
        targetRect.bottom = boundsRect.bottom;
        OffsetRect(&targetRect, 5, 5);
        self->m_renderer->DrawSpriteBlend(0, -1, g_loadingTextures[g_loadingFrame], &targetRect, &boundsRect, 0);
    }
}

long LCORE::ProcessMessage(LPBYTE pMData)
{
    try
    {
        ENGINE_CONFIG *coreSettings;
        ENGINE_CONFIG configView;
        char townName[72];
        dword reserved8;
        int msgCmd;
        PLAYER *dialogPlayer;
        dword headerField0;
        char *menuPath;
        int targetIndex;
        byte *payload;
        char *messagePtr;
        int islandCounter;
        dword notifyArg;
        int marqueIdx;

        if (m_sequenceTimer > 0 || !pMData)
            return 0;

        payload = (byte *)pMData;
        headerField0 = ((MESSAGE_CURSOR *)payload)->head.id;
        msgCmd = (int)((MESSAGE_CURSOR *)payload)->head.type;
        reserved8 = ((MESSAGE_CURSOR *)payload)->head.source;
        dialogPlayer = (PLAYER *)((MESSAGE_CURSOR *)payload)->head.command;
        payload = (byte *)&((MESSAGE_CURSOR *)payload)->payload;

        switch (msgCmd)
        {
            case MSG_ENGINE_SET_LOADING:
                UpdateLoading(this);
                break;
            case MSG_CORE_GET_CONTROLS:
                return (dword)&g_controls;
            case MSG_CORE_PLAY_CINEMA:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                m_questCheckPending = 1;
                m_state = LCORE_STATE_INTERFACE;
                if (g_menuCinemaPlay)
                {
                    strcpy(m_menuName, g_menuCinemaPlay);
                    if (payload)
                        strcpy(m_subName, (const char *)payload);
                    else
                        strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        m_cinemaMenuReady = 0;
                    }
                }
                m_returnToMenu = 1;
                unk_330 = 1;
                m_slots[0].iface->SetWatcherLimit(1);
                m_slots[0].name[0] = 0;
                break;
            case MSG_CORE_SET_MUSIC:
                m_musicPending = 1;
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                strcpy(m_musicName, (const char *)payload);
                break;
            case MSG_CORE_SET_ESCAPE_BLOCKED:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                if (notifyArg)
                    m_escapeBlocked = 1;
                else
                    m_escapeBlocked = 0;
                break;
            case MSG_CORE_GET_SCREENSHOT:
                return (dword)m_screenTexture;
            case MSG_CORE_GET_INTERFACE:
                return (dword)m_slots[0].iface;
            case MSG_CORE_SAVE_GAME:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                wsprintfA(NewFileName, "resource\\saves\\%s", (const char *)payload);
                SaveGame(NewFileName);
                break;
            case MSG_CORE_LOAD_GAME:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                wsprintfA(NewFileName, "resource\\saves\\%s", (const char *)payload);
                LoadGame(NewFileName);
                break;
            case MSG_CORE_FIND_PLAYER_BY_LOCATION:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                return (dword)FindPlayerByLocation((PLAYER_LOCATION *)payload);
            case MSG_CORE_GET_PLAYER:
                if (m_selectedPlayer < 0)
                    return 0;
                return (dword)m_players[m_selectedPlayer];
            case MSG_CORE_END_CINEMA:
                unk_330 = 0;
                if (m_returnToMenu)
                {
                    SetCoreMenu(this, g_menuQuit, LCORE_STATE_INTERFACE);
                    m_cinemaMenu = 0;
                    break;
                }
                if (!m_slots[0].name[0])
                {
                    RestoreGameState();
                    m_cinemaMenu = 0;
                    break;
                }
                {
                    if (m_cinemaMenu && m_cinemaMenuReady)
                    {
                        m_cinemaMenu = 0;
                        switch (m_location.m_type)
                        {
                            case PLAYER_LOCATION_TYPE_SHIP:
                                SetCoreMenu(this, g_menuSeaSector, LCORE_STATE_MAIN);
                                break;
                            case PLAYER_LOCATION_TYPE_STREET:
                            case PLAYER_LOCATION_TYPE_TAVERN:
                            case PLAYER_LOCATION_TYPE_STORE:
                            case PLAYER_LOCATION_TYPE_SHIPYARD:
                            case PLAYER_LOCATION_TYPE_TOWNHALL:
                                SetCoreMenu(this, g_menuLandSector, LCORE_STATE_MAIN);
                                break;
                            case PLAYER_LOCATION_TYPE_FORT:
                                SetCoreMenu(this, g_menuBoarding, LCORE_STATE_MAIN);
                                break;
                            default:
                                break;
                        }
                        m_cinemaMenuReady = 0;
                        break;
                    }
                    if (_strcmpi(m_slots[m_mode].name, "cinema"))
                        m_mode = LCORE_MODE_MAIN;
                    else
                        m_mode = m_previousMode;
                    m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
                    VAPI_SEND_MESSAGE_OF(m_slots[m_mode].iface)(m_slots[m_mode].iface, MSG_ENGINE_DEACTIVATE_INTERFACE,
                                                                m_slots[m_mode].iface->GetSelectedEntityId(), 0, "l",
                                                                1);
                    coreSettings = (ENGINE_CONFIG *)m_api->GetGameConfig();
                    if (coreSettings->antialiasModeBytes[0] & 1)
                        m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
                    m_api->SetFrameFlags(4);
                    configView.changeFlags = 16;
                    configView.clearScreen = 0;
                    m_api->ChangeMode(&configView, 0);
                    m_cinemaMenu = 0;
                    break;
                }
            case MSG_CORE_CHECK_QUESTS:
                if (!m_questCheckPending)
                    break;
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_questAdvanced = 0;
                    CheckQuests();
                } while (m_questAdvanced);
                m_questCheckPending = 0;
                break;
            case MSG_CORE_START_NEW_GAME:
                if (GetAsyncKeyState(VK_SHIFT) < 0)
                {
                    RestoreGameState();
                    break;
                }
                m_questCheckPending = 1;
                m_state = LCORE_STATE_INTERFACE;
                if (g_menuCinemaIntro)
                {
                    strcpy(m_menuName, g_menuCinemaIntro);
                    if (g_subMenuIntro)
                        strcpy(m_subName, g_subMenuIntro);
                    else
                        strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        m_cinemaMenuReady = 0;
                    }
                }
                m_slots[0].name[0] = 0;
                m_returnToMenu = 0;
                break;
            case MSG_CORE_INTRO_FINISHED:
                unk_330 = 0;
                if (m_returnToMenu)
                {
                    SetCoreMenu(this, g_menuReturn, LCORE_STATE_INTERFACE);
                }
                m_slots[0].iface->SetWatcherLimit(-1);
                break;
            case MSG_ENGINE_EVENT:
                HandlePlayerDeath((CORE_PACKET *)pMData);
                break;
            case MSG_CORE_SET_INTERFACE_DATA:
                m_cinemaMenu = 0;
                m_interfaceDataSize = *reinterpret_cast<int *>(payload);
                payload += sizeof(dword);
                if (m_interfaceDataSize <= 0)
                    break;
                m_interfaceData = realloc(m_interfaceData, m_interfaceDataSize);
                if (m_interfaceData)
                    memcpy(m_interfaceData, payload, m_interfaceDataSize);
                else
                    m_interfaceDataSize = 0;
                break;
            case MSG_CORE_SET_STATUS_MESSAGE:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                if ((int)notifyArg > 0)
                {
                    messagePtr = (char *)payload;
                    payload += notifyArg;
                    m_messageFlags = *reinterpret_cast<int *>(payload);
                    payload += sizeof(dword);
                    notifyArg = *reinterpret_cast<dword *>(payload);
                    payload += sizeof(dword);
                    SetStatusMessage(messagePtr, m_messageFlags, (int)notifyArg);
                }
                else
                {
                    SetStatusMessage(0, 0, 0);
                }
                break;
            case MSG_CORE_LOAD_ACTION:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                g_action.LoadAction(m_slots[m_mode].iface, (const char *)payload);
                break;
            case MSG_DIALOG_TERMINAL_CLOSE:
                m_api->SetupCursor(2, 0);
                break;
            case MSG_CORE_UPDATE_NATION_MARQUE:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                marqueIdx = *reinterpret_cast<int *>(payload);
                payload += sizeof(dword);
                if ((int)notifyArg != m_selectedPlayer)
                    break;
                if (m_players[m_selectedPlayer]->m_profile.m_nation < 0
                    || m_players[m_selectedPlayer]->m_profile.m_nation >= NATION_COUNT)
                    m_players[m_selectedPlayer]->m_profile.m_nation = NATION_ENGLAND;
                if (marqueIdx < 0 || marqueIdx >= NATION_COUNT)
                    marqueIdx = 0;
                if (g_marqueStates[marqueIdx] == MARQUE_LOYAL)
                    g_marqueStates[marqueIdx] = MARQUE_HOSTILE;
                g_marqueStates[m_players[m_selectedPlayer]->m_profile.m_nation] = MARQUE_LOYAL;
                break;
            case MSG_CORE_SET_PLAYER_LOCATION:
                targetIndex = *reinterpret_cast<int *>(payload);
                payload += sizeof(dword);
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                if (targetIndex >= 0 && targetIndex != m_selectedPlayer)
                {
                    if (targetIndex < m_playerCount)
                    {
                        memcpy(&m_players[targetIndex]->m_profile.m_location, payload, sizeof(PLAYER_LOCATION));
                    }
                    payload += sizeof(PLAYER_LOCATION);
                    break;
                }
                SaveAuto();
                m_prevLocation = m_location;
                memcpy(&m_location, payload, sizeof(PLAYER_LOCATION));
                payload += sizeof(PLAYER_LOCATION);
                SyncLocationToPlayers();
                if (!m_cinemaMenu)
                {
                    switch (m_location.m_type)
                    {
                        case PLAYER_LOCATION_TYPE_SHIP:
                            SetCoreMenu(this, g_menuSeaSector, LCORE_STATE_MAIN);
                            break;
                        case PLAYER_LOCATION_TYPE_STREET:
                        case PLAYER_LOCATION_TYPE_TAVERN:
                        case PLAYER_LOCATION_TYPE_STORE:
                        case PLAYER_LOCATION_TYPE_SHIPYARD:
                        case PLAYER_LOCATION_TYPE_TOWNHALL:
                            SetCoreMenu(this, g_menuLandSector, LCORE_STATE_MAIN);
                            break;
                        case PLAYER_LOCATION_TYPE_FORT:
                            SetCoreMenu(this, g_menuBoarding, LCORE_STATE_MAIN);
                            break;
                        default:
                            break;
                    }
                }
                unk_984 = 1;
                m_cinemaMenuReady = 1;
                return 0;
            case MSG_CORE_SET_ISLAND_NATION:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                memcpy(townName, payload, sizeof(townName));
                payload += sizeof(townName);
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                for (islandCounter = 0;; ++islandCounter)
                {
                    if (islandCounter >= (int)g_worldTable.count)
                        break;
                    if (!_strcmpi(g_worldTable.islands[islandCounter].name, townName))
                    {
                        g_worldTable.islands[islandCounter].nation = (int)notifyArg;
                        return 0;
                    }
                }
                break;
            case MSG_CORE_SET_LOCATION:
                SaveAuto();
                m_prevLocation = m_location;
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                memcpy(&m_location, payload, sizeof(PLAYER_LOCATION));
                payload += sizeof(PLAYER_LOCATION);
                SyncLocationToPlayers();
                break;
            case MSG_CORE_LOAD_QUEST:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                strcpy(NewFileName, (const char *)payload);
                strcat(NewFileName, ".ql");
                LoadQuest(NewFileName, 1);
                m_questCheckPending = 1;
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_questAdvanced = 0;
                    CheckQuests();
                } while (m_questAdvanced);
                m_questCheckPending = 0;
                break;
            case MSG_CORE_SET_STORYLINE_QUEST:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                strcpy(ExistingFileName, (const char *)payload);
                payload += notifyArg;
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                SetStoryLineQuest(ExistingFileName, (char *)payload);
                break;
            case MSG_CORE_ADVANCE_STORY:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                ProcessStoryPacket(this, (const char *)payload);
                break;
            case MSG_CORE_RETURN_TO_MAIN_MENU:
                m_mode = LCORE_MODE_MAIN;
                m_cinemaMenu = 0;
                m_api->SetWorldState(2, m_slots[0].handle, 0);
                VAPI_SEND_MESSAGE_OF(m_slots[m_mode].iface)(m_slots[m_mode].iface, MSG_ENGINE_DEACTIVATE_INTERFACE,
                                                            m_slots[m_mode].iface->GetSelectedEntityId(), 0, "l", 1);
                coreSettings = (ENGINE_CONFIG *)m_api->GetGameConfig();
                if (coreSettings->antialiasModeBytes[0] & 1)
                    m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
                m_api->SetupCursor(m_previousViewMode, 0);
                configView.changeFlags = 16;
                configView.clearScreen = 0;
                m_api->ChangeMode(&configView, 0);
                break;
            case MSG_CORE_SHOW_INTERFACE:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                menuPath = (char *)payload;
                payload += notifyArg;
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                m_questCheckPending = 1;
                m_state = LCORE_STATE_INTERFACE;
                if (menuPath)
                {
                    strcpy(m_menuName, menuPath);
                    if (payload)
                        strcpy(m_subName, (const char *)payload);
                    else
                        strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        m_cinemaMenuReady = 0;
                    }
                }
                break;
            case MSG_CORE_LOAD_SUBLEVEL:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                menuPath = (char *)payload;
                payload += notifyArg;
                m_subPlayer = *reinterpret_cast<PLAYER **>(payload);
                payload += sizeof(dword);
                m_state = LCORE_STATE_SUBLEVEL;
                strcpy(m_menuName, menuPath);
                break;
            case MSG_CORE_SHOW_MAIN_INTERFACE:
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                menuPath = (char *)payload;
                payload += notifyArg;
                notifyArg = *reinterpret_cast<dword *>(payload);
                payload += sizeof(dword);
                m_questCheckPending = 1;
                m_state = LCORE_STATE_MAIN;
                if (menuPath)
                {
                    strcpy(m_menuName, menuPath);
                    if (payload)
                        strcpy(m_subName, (const char *)payload);
                    else
                        strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        m_cinemaMenuReady = 0;
                    }
                }
                break;
            case MSG_CORE_OPEN_DIALOG_TERMINAL:
                OpenDialogTerminal(dialogPlayer);
                break;
            case MSG_CORE_ACTIVATE_INTERFACE:
                if (m_cinemaMenu)
                {
                    m_cinemaMenuReady = 1;
                    break;
                }
                switch (m_location.m_type)
                {
                    case PLAYER_LOCATION_TYPE_SHIP:
                        SetCoreMenu(this, g_menuSeaSector, LCORE_STATE_MAIN);
                        break;
                    case PLAYER_LOCATION_TYPE_STREET:
                    case PLAYER_LOCATION_TYPE_TAVERN:
                    case PLAYER_LOCATION_TYPE_STORE:
                    case PLAYER_LOCATION_TYPE_SHIPYARD:
                    case PLAYER_LOCATION_TYPE_TOWNHALL:
                        SetCoreMenu(this, g_menuLandSector, LCORE_STATE_MAIN);
                        break;
                    case PLAYER_LOCATION_TYPE_FORT:
                        SetCoreMenu(this, g_menuBoarding, LCORE_STATE_MAIN);
                        break;
                    default:
                        break;
                }
                break;
            case MSG_CORE_RESTORE_GAME_STATE:
                RestoreGameState();
                break;
            case MSG_CORE_IS_GAME_ACTIVE:
                return strlen(m_slots[0].name) > 0;
            default:
                break;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreProcessMessageName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreProcessMessageName);
        throw;
    }
    return 1;
}
