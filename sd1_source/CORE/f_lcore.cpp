#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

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

LCORE::LCORE()
{
    m_selectedPlayer = -1;
    m_state = LCORE_STATE_NONE;
    m_dialogWindow = -1;
    m_playerCount = 0;
    memset(&g_coreTable, 0, sizeof(g_coreTable));
    m_players = 0;
    unk_2E8 = 0;
    m_interfaceData = 0;
    m_interfaceDataSize = 0;
    m_scriptCount = 0;
    m_returnToMenu = 0;
    unk_330 = 0;
    m_questCheckPending = 0;
    m_loadedSeaWorld = 0;
    m_loadedLandWorld = 0;
    m_escapeBlocked = 0;
    m_musicPending = 0;
    m_forceInterfaceReload = 0;
    m_paused = 0;
    m_previousMode = 0;
    g_loadingFrame = 0;
    unk_994 = 0;
    m_cdPresent = 1;
}

LCORE::~LCORE()
{
    int i;
    if (m_players)
    {
        for (i = 0; i < m_playerCount; ++i)
        {
            PLAYER *player = m_players[i];
            if (player)
                delete player;
        }
    }
    if (m_players)
        free(m_players);
    m_players = 0;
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
            operator delete(script);
        }
    }
    m_scriptCount = 0;
    if (m_screenTexture >= 0)
    {
        m_renderer->ReleaseSprite(m_screenTexture);
        m_screenTexture = INVALID_TEXTURE;
    }
    for (i = 0; i < (int)(CORE_LOADING_TEXTURE_COUNT); ++i)
    {
        if (g_loadingTextures[i] < 0)
            continue;
        m_renderer->ReleaseSprite(g_loadingTextures[i]);
    }
}

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new LCORE;
}

BOOL LCORE::Init(void *_API)
{
    m_api = (VAPI *)_API;
    int i;
    LOCALIZED_PATH *path;
    if (!_API)
        return 0;
    g_log = (LOG *)m_api->GetLog();
    try
    {
        m_service = (SERVICE *)m_api->GetService(-1, 2);
        if (!m_service)
            return 0;
        m_renderer = (API2D *)m_api->GetService(-1, 1);
        if (!m_renderer)
            return 0;
        m_audio = (SOUND_API *)m_api->GetService(-1, 3);
        if (!m_audio)
            return 0;
        m_movieApi = m_api->GetService(-1, 4);
        if (!m_movieApi)
            return 0;
        m_sequenceTimer = 0;
        i = 0;
        while (i < (int)(CORE_LOADING_TEXTURE_COUNT))
        {
            wsprintfA(NewFileName, "loading%d.tga", i);
            g_loadingTextures[i] = m_renderer->LoadSprite(NewFileName);
            ++i;
        }
        m_fadeLevel = 1.0f;
        unk_984 = 0;
        m_cinemaMenuReady = 1;
        m_cinemaMenu = 0;
        m_flags = 1;
        m_api->SetFrameFlags(2);
        m_screenTexture = INVALID_TEXTURE;
        memset(g_marqueStates, 0, sizeof(g_marqueStates));
        g_marqueStates[NATION_ENGLAND] = MARQUE_NEUTRAL;
        g_marqueStates[NATION_FRANCE] = MARQUE_NEUTRAL;
        g_marqueStates[NATION_PIRATE] = MARQUE_HOSTILE;
        g_marqueStates[NATION_SPAIN] = MARQUE_HOSTILE;
        g_marqueStates[NATION_AMERICA] = MARQUE_LOYAL;
        m_previousViewMode = 1;
        for (i = 0; i < (int)(CORE_LCORE_SLOT_COUNT); ++i)
        {
            m_slots[i].handle = m_api->CreateCore(0);
            if (m_slots[i].handle < 0)
                return 0;
            m_slots[i].iface = (VAPI *)m_api->GetCoreInterface(m_slots[i].handle);
            if (!m_slots[i].iface)
                return 0;
            m_slots[i].name[0] = 0;
        }
        LoadWorldTables();
        ClearGameData();
        LoadCharacterFiles();
        m_returnToMenu = 0;
        if (m_selectedPlayer >= 0 && m_players)
        {
            m_location = m_players[m_selectedPlayer]->m_profile.m_location;
        }
        m_questCheckPending = 1;
        m_state = LCORE_STATE_INTERFACE;
        if (g_menuDefault)
        {
            strcpy(m_menuName, g_menuDefault);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, g_menuCinema))
            {
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
                m_cinemaMenuReady = 0;
            }
        }
        UpdateLoadingScreen();
        ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (!env)
            return 0;
        path = new LOCALIZED_PATH(g_pathSub, g_pathLogic, env->language);
        if (!path)
            return 0;
        for (i = 0; i < (int)(CORE_EVENT_TEXT_COUNT); ++i)
        {
            g_eventText[i][0] = 0;
            path->ResolveKey(g_eventText[i], g_eventNames[i]);
        }
        delete path;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreInitName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreInitName);
        throw;
    }
}

void LCORE::Tick(int delta)
{
    if (!strlen(m_message) && strlen(m_pendingMessage) && (m_pendingMessageFlags & 1) != 0)
    {
        float progress = m_audio->GetMusicProgress(0);
        if (progress >= 1.0f || progress < 0.0f)
        {
            m_pendingMessageFlags &= ~1;
            SetStatusMessage(m_pendingMessage, m_pendingMessageFlags, m_pendingMessageTimer);
            return;
        }
    }
    if (strlen(m_message))
    {
        if ((m_messageFlags & 6) != 0)
            m_messageTimer -= delta;
        if (m_messageTimer <= 0)
        {
            m_audio->ControlMusic(0);
            m_audio->PlayMusic(m_message, m_messageFlags & 8);
            m_messageFlags = 0;
            m_message[0] = 0;
        }
    }
}

void LCORE::SetStatusMessage(char *text, int flags, int time)
{
    char current[256];
    float progress = m_audio->GetMusicProgress((dword)current);
    if (!text || _strcmpi(current, text) || progress < 0.0f)
    {
        if (flags & 1)
        {
            if (!text || !strlen(text))
            {
                m_pendingMessage[0] = 0;
                m_pendingMessageFlags = 0;
                m_pendingMessageTimer = 0;
                return;
            }
            strcpy(m_pendingMessage, text);
            int messageFlags = m_messageFlags;
            m_pendingMessageFlags = flags;
            m_pendingMessageTimer = time;
            if (messageFlags)
            {
                messageFlags &= ~8;
                m_messageFlags = messageFlags;
            }
            m_audio->ControlMusic(-1);
        }
        else if (text && strlen(text))
        {
            if (flags == 0)
            {
                m_audio->ControlMusic(0);
                m_audio->PlayMusic(text, 0);
                m_message[0] = 0;
                m_messageFlags = 0;
                m_messageTimer = 0;
            }
            else
            {
                strcpy(m_message, text);
                m_messageFlags = flags;
                m_messageTimer = time;
                if (flags & 2)
                    m_audio->ControlMusic(time);
            }
            m_pendingMessage[0] = 0;
            m_pendingMessageFlags = 0;
            m_pendingMessageTimer = 0;
        }
        else
        {
            m_message[0] = 0;
            m_messageFlags = 0;
            m_messageTimer = 0;
        }
    }
}

long LCORE::Execute(dword DeltaTime)
{
    try
    {
        if (!m_cdPresent)
        {
            UpdateLoadingScreen();
            return 0;
        }
        if (m_sequenceTimer > 0)
        {
            m_sequenceTimer -= (int)DeltaTime;
            if (m_sequenceTimer < 0)
                m_sequenceTimer = 0;
            return 0;
        }
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer]->m_levelUpPending)
        {
            wsprintfA(NewFileName, g_eventText[0]);
            g_action.LogMessage((int)m_slots[0].iface, NewFileName);
            m_players[m_selectedPlayer]->m_levelUpPending = 0;
        }
        switch (m_state)
        {
            case LCORE_STATE_MAIN:
                unk_994 = 1;
                if (m_mode == LCORE_MODE_SUBLEVEL)
                {
                    m_api->DestroyCore(m_slots[2].handle);
                    m_slots[m_mode].handle = m_api->CreateCore(0);
                    m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
                }
                LoadMain(m_menuName, m_subName);
                break;
            case LCORE_STATE_INTERFACE:
                LoadInterface(m_menuName, m_subName);
                break;
            case LCORE_STATE_SUBLEVEL:
                LoadSublevel(m_menuName, m_subPlayer);
                break;
        }
        Tick(DeltaTime);
        m_state = LCORE_STATE_NONE;
        if (!m_paused && m_mode)
            m_api->GetSetTimeScale(1.0f, 0);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreExecuteName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreExecuteName);
        throw;
    }
    return 1;
}

long LCORE::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        switch (iMsg)
        {
            case WM_KEYDOWN:
                switch (wParam)
                {
                    case VK_PAUSE:
                        if (!m_paused)
                            SetPause(1);
                        else
                            SetPause(0);
                        return 0;
                    case VK_ESCAPE:
                        if (m_sequenceTimer > 0)
                            m_sequenceTimer = 0;
                        if (!m_escapeBlocked && !m_mode)
                        {
                            if (!m_slots[0].iface || m_slots[0].iface->FindEntityByName("dialog_terminal", 0) <= 0)
                            {
                                SetCoreMenu(this, g_menuEsc, LCORE_STATE_INTERFACE);
                            }
                        }
                        return 0;
                    default:
                        switch (g_controls.Find(0, wParam))
                        {
                            case 20:
                                if (m_mode != LCORE_MODE_INTERFACE && m_mode != LCORE_MODE_SUBLEVEL)
                                {
                                    SetCoreMenu(this, g_menuStatus, LCORE_STATE_INTERFACE);
                                }
                                break;
                            case 22:
                            {
                                if (m_mode)
                                    break;
                                if (!strlen(m_slots[0].name)
                                    || m_slots[0].iface->FindEntityByName("dialog_terminal", 0) > 0)
                                    return 0;
                                m_api->DestroyCore(m_slots[1].handle);
                                m_slots[1].handle = m_api->CreateCore(0);
                                if (m_slots[1].handle > 0)
                                {
                                    m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(m_slots[1].handle);
                                    strcpy(m_slots[1].name, "empty");
                                }
                                g_loadingFrame = 0;
                                if (g_quickSaveImagePath)
                                {
                                    int tex = m_renderer->LoadSprite(g_quickSaveImagePath);
                                    if (tex >= 0)
                                    {
                                        RECT src;
                                        RECT rect;
                                        m_renderer->GetSpriteRect(tex, &src);
                                        LONG right = src.right;
                                        rect.left = src.left;
                                        rect.top = src.top;
                                        rect.right = right;
                                        rect.bottom = src.bottom;
                                        OffsetRect(&rect, 5, 5);
                                        m_renderer->DrawSpriteBlend(0, -1, tex, &rect, &src, 0);
                                        m_renderer->ReleaseSprite(tex);
                                    }
                                }
                                SaveGame("resource\\saves\\quicksave.sav");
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
                                if (m_screenTexture < 0)
                                    break;
                                RECT iconRect;
                                iconRect.left = 0;
                                iconRect.top = 0;
                                iconRect.right = 116;
                                iconRect.bottom = 89;
                                int iconTexture = m_renderer->CreateSprite(&iconRect);
                                RECT uvRect;
                                m_renderer->GetSpriteRect(m_screenTexture, &uvRect);
                                m_renderer->DrawSpriteBlend(0, iconTexture, m_screenTexture, &iconRect, &uvRect, 0);
                                m_renderer->SaveScreenTga(iconTexture, "resource\\saves\\quicksave.tga");
                                m_renderer->ReleaseSprite(iconTexture);
                                break;
                            }
                            case 23:
                                m_api->DestroyCore(m_slots[1].handle);
                                m_slots[1].handle = m_api->CreateCore(0);
                                if (m_slots[1].handle > 0)
                                {
                                    m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(m_slots[1].handle);
                                    strcpy(m_slots[1].name, "empty");
                                }
                                LoadGame("resource\\saves\\quicksave.sav");
                                break;
                            case 15:
                                if (!m_mode && !m_paused)
                                    m_api->GetSetTimeScale(5.0f, 0);
                                break;
                        }
                        break;
                }
                break;
            case WM_KEYUP:
                if (g_controls.Find(0, wParam) == 15 && !m_paused)
                    m_api->GetSetTimeScale(1.0f, 0);
                break;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreProcessMessageArgsName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreProcessMessageArgsName);
        throw;
    }
    return 0;
}

long LCORE::Realize(dword delta, long viewIndex)
{
    if (m_cdPresent)
        return 0;
    ENGINE_CONFIG view;
    view.changeFlags = 16;
    view.clearScreen = 1;
    m_api->ChangeMode(&view, 0);
    m_api->SetFrameFlags(2);
    if (g_noCdMessageImagePath)
    {
        int texture = m_renderer->LoadSprite(g_noCdMessageImagePath);
        if (texture >= 0)
        {
            RECT src;
            m_renderer->GetSpriteRect(texture, &src);
            RECT rect;
            rect.left = src.left;
            rect.top = src.top;
            rect.right = src.right;
            rect.bottom = src.bottom;
            int screenSize[2];
            m_api->GetScreenSize(screenSize);
            OffsetRect(&rect, (screenSize[0] - src.right) / 2, (screenSize[1] - src.bottom) / 2);
            m_renderer->DrawSpriteBlend(0, -2, texture, &rect, &src, 0);
            m_renderer->ReleaseSprite(texture);
        }
    }
    return 0;
}

void LCORE::ClearGameData()
{
    m_api->DestroyCore(m_slots[0].handle);
    m_slots[0].handle = m_api->CreateCore(0);
    m_slots[0].iface = (VAPI *)m_api->GetCoreInterface(m_slots[0].handle);
    m_slots[0].name[0] = 0;
    m_api->DestroyCore(m_slots[2].handle);
    m_slots[2].handle = m_api->CreateCore(0);
    m_slots[2].iface = (VAPI *)m_api->GetCoreInterface(m_slots[2].handle);
    m_slots[2].name[0] = 0;
    if (m_players)
    {
        for (int i = 0; i < m_playerCount; ++i)
        {
            PLAYER *player = m_players[i];
            if (player)
                delete player;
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
    wsprintfA(fileName, "RESOURCE\\CHARACTERS\\*.mtx");
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;
    wsprintfA(fileName, "RESOURCE\\CHARACTERS\\%s", findData.cFileName);
    HANDLE hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    DWORD fileSize = GetFileSize(hFile, 0);
    CloseHandle(hFile);
    m_playerCount = 1;
    while (FindNextFileA(hFind, &findData))
        ++m_playerCount;
    FindClose(hFind);
    PLAYER_RECORD *playerSave = (PLAYER_RECORD *)malloc(fileSize);
    if (!playerSave)
        return 0;
    m_players = (PLAYER **)malloc(sizeof(PLAYER *) * m_playerCount);
    if (!m_players)
    {
        free(playerSave);
        return 0;
    }
    DWORD read;
    for (int i = 0; i < m_playerCount; ++i)
    {
        wsprintfA(fileName, "RESOURCE\\CHARACTERS\\*.mtx");
        if (i == 0)
            hFind = FindFirstFileA(fileName, &findData);
        else
            FindNextFileA(hFind, &findData);
        PLAYER *player = new PLAYER;
        m_players[i] = player;
        if (!player)
        {
            for (int j = 0; j < i; ++j)
            {
                if (m_players[j])
                    delete m_players[j];
            }
            FindClose(hFind);
            free(playerSave);
            return 0;
        }
        wsprintfA(fileName, "RESOURCE\\CHARACTERS\\%s", findData.cFileName);
        HANDLE fileHandle = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        ReadFile(fileHandle, playerSave, fileSize, &read, 0);
        CloseHandle(fileHandle);
        m_players[i]->LoadFromBuffer(playerSave);
        PLAYER *current = m_players[i];
        if (current->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            m_selectedPlayer = i;
            m_prevLocation = current->m_profile.m_location;
            m_prevLocation.m_type = PLAYER_LOCATION_TYPE_VOID;
            ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if (env)
                m_players[i]->m_block.m_flags = env->languageMask;
            if (m_players[i]->m_block.m_flags & 4)
                m_players[i]->m_profile.m_freeSkillPoints = 5;
            else if (m_players[i]->m_block.m_flags & 8)
                m_players[i]->m_profile.m_freeSkillPoints = 4;
            else
                m_players[i]->m_profile.m_freeSkillPoints = 3;
        }
        m_players[i]->SetNameTables(g_goodsNames, g_itemNames);
        PLAYER *metaPlayer = m_players[i];
        metaPlayer->m_pointers.m_pMarqueStates = &g_marqueStates[0];
        metaPlayer->m_pointers.m_pWorldTable = &g_worldTable.count;
        int length = (int)strlen(findData.cFileName) + 1;
        if (length > PLAYER_PROFILE_NAME_CAPACITY)
            length = PLAYER_PROFILE_NAME_CAPACITY;
        PLAYER *namePlayer = m_players[i];
        memcpy(namePlayer->m_profile.m_name, findData.cFileName, length);
        namePlayer->m_profile.m_name[length - 5] = 0;
        wsprintfA(fileName, "RESOURCE\\SHIPS\\%s", namePlayer->m_profile.m_shipName);
        HANDLE ship = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (ship != INVALID_HANDLE_VALUE)
        {
            ReadFile(ship, &length, sizeof(length), &read, 0);
            ReadFile(ship, &m_players[i]->m_ship, sizeof(m_players[i]->m_ship), &read, 0);
            ReadFile(ship, &m_players[i]->m_shipSkills, sizeof(m_players[i]->m_shipSkills), &read, 0);
            CloseHandle(ship);
        }
        m_players[i]->UpdateExperience(0);
        m_players[i]->m_date.Set(1601, 6, 12, 17, 0);
        m_players[i]->m_state = 3;
        if (m_players[i]->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            m_players[i]->m_shipSkills.m_viewState = 5;
    }
    FindClose(hFind);
    free(playerSave);
    if (m_selectedPlayer >= 0)
        g_action.SetData(m_players[m_selectedPlayer], m_players, m_playerCount, (int)m_audio);
    return 1;
}

int LCORE::SyncLocationToPlayers()
{
    if (m_selectedPlayer < 0)
        return 0;
    PLAYER *selected = m_players[m_selectedPlayer];
    selected->m_profile.m_location = m_location;
    for (int ci = 1; ci < (int)(PLAYER_CHILD_CAPACITY); ++ci)
    {
        PLAYER *player = selected->m_children[ci];
        if (player)
        {
            int locType = m_location.m_type;
            player->m_profile.m_location = m_location;
            if (locType >= PLAYER_LOCATION_TYPE_TAVERN
                && (locType <= PLAYER_LOCATION_TYPE_TOWNHALL || locType == PLAYER_LOCATION_TYPE_FORT))
                player->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_STREET;
        }
    }
    for (int si = 0; si < (int)(PLAYER_SLOT_CAPACITY); ++si)
    {
        PLAYER *player = selected->m_slotBlock.m_slots[si];
        if (player)
        {
            int locType = m_location.m_type;
            player->m_profile.m_location = m_location;
            if (locType >= PLAYER_LOCATION_TYPE_TAVERN
                && (locType <= PLAYER_LOCATION_TYPE_TOWNHALL || locType == PLAYER_LOCATION_TYPE_FORT))
                player->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_STREET;
        }
    }
    return 1;
}

int LCORE::LoadWorldTables()
{
    IDF idf;
    if (!idf.Open("resource\\worlds\\goods.idf"))
        return 0;
    int count = (int)idf.m_recordCount;
    for (int i = 0; i < count; ++i)
    {
        const char *fieldValue = idf.FindField(i, "name");
        if (fieldValue)
            strcpy(g_goodsNames[i], fieldValue);
    }
    idf.Close();
    if (!idf.Open("resource\\worlds\\items.idf"))
        return 0;
    count = (int)idf.m_recordCount;
    for (int j = 0; j < count; ++j)
    {
        const char *fieldValue = idf.FindField(j, "name");
        if (fieldValue)
            strcpy(g_itemNames[j], fieldValue);
    }
    idf.Close();
    if (!idf.Open("resource\\worlds\\islands_x.idf"))
        return 0;
    g_worldTable.count = idf.m_recordCount;
    if ((int)g_worldTable.count >= CORE_WORLD_ISLAND_COUNT)
        g_worldTable.count = CORE_WORLD_ISLAND_COUNT;
    for (int k = 0; k < (int)g_worldTable.count; ++k)
    {
        const char *fieldValue = idf.FindField(k, "nation");
        if (fieldValue)
            g_worldTable.islands[k].nation = atoi(fieldValue);
        else
            g_worldTable.islands[k].nation = NATION_ENGLAND;
        const char *name = idf.FindField(k, "name");
        if (name)
            strcpy(g_worldTable.islands[k].name, name);
        else
            strcpy(g_worldTable.islands[k].name, "unknown");
    }
    idf.Close();
    return 1;
}
