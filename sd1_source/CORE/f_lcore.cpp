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
    m_dialogWindow = -1;
    memset(&g_coreTable, 0, 0x1FF0);
    m_playerCount = 0;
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
            CORE_PLAYER *p = m_players[i];
            if (p)
                delete p;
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
        CORE_SCRIPT *s = m_scripts[i];
        if (s)
        {
            s->FreeBuffer();
            operator delete(s);
        }
    }
    m_scriptCount = 0;
    if (m_screenTexture >= 0)
    {
        m_renderer->ReleaseSprite(m_screenTexture);
        m_screenTexture = -1;
    }
    for (i = 0; i < 3; ++i)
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

dword LCORE::Init(void *_API)
{
    m_api = (VAPI *)_API;
    int i;
    CORE_PATH *path;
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
        while (i < 3)
        {
            wsprintfA(NewFileName, g_loadingFramePathFormat, i);
            g_loadingTextures[i] = m_renderer->LoadSprite(NewFileName);
            ++i;
        }
        m_fadeLevel = 1.0f;
        unk_984 = 0;
        unk_988 = 1;
        m_cinemaMenu = 0;
        m_ready = 1;
        m_api->SetFrameFlags(2);
        m_screenTexture = -1;
        memset(g_marqueStates, 0, sizeof(g_marqueStates));
        g_marqueStates[0] = 0;
        g_marqueStates[2] = 0;
        g_marqueStates[1] = 2;
        g_marqueStates[3] = 2;
        g_marqueStates[4] = 1;
        m_previousViewMode = 1;
        for (i = 0; i < 3; ++i)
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
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        m_questCheckPending = 1;
        m_state = 1;
        if (g_menuDefault)
        {
            strcpy(m_menuName, g_menuDefault);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, g_menuCinema))
            {
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
                unk_988 = 0;
            }
        }
        UpdateLoadingScreen();
        CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
        if (!env)
            return 0;
        path = new CORE_PATH(g_pathSub, g_pathLogic, env->lang);
        if (!path)
            return 0;
        for (i = 0; i < 27; ++i)
        {
            g_eventText[i][0] = 0;
            path->ResolveText(g_eventText[i], g_eventNames[i]);
        }
        delete path;
        return 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_lcoreInitName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreInitName);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10004170 . 0x10004440: status message and update.
// ---------------------------------------------------------------------------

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
    if (_strcmpi(current, text) || progress < 0.0f)
    {
        if (flags & 1)
        {
            if (!text || !strlen(text))
            {
                m_pendingMessage[0] = 0;
                m_pendingMessageFlags = 0;
                m_pendingMessageTimer = 0;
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

dword LCORE::Execute(dword DeltaTime)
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
            case 0:
                unk_994 = 1;
                if (m_mode == 2)
                {
                    m_api->DestroyCore(m_slots[2].handle);
                    m_slots[m_mode].handle = m_api->CreateCore(0);
                    m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
                }
                LoadMain(m_menuName, m_subName);
                break;
            case 1:
                LoadInterface(m_menuName, m_subName);
                break;
            case 2:
                LoadSublevel(m_menuName, m_subPlayer);
                break;
        }
        Tick(DeltaTime);
        m_state = -1;
        if (!m_paused && m_mode)
            m_api->GetSetTimeScale(1.0f, 0);
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// ---------------------------------------------------------------------------
// 0x10004680: ProcessMessage(iMsg, wParam, lParam).
// ---------------------------------------------------------------------------

dword LCORE::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        switch (iMsg)
        {
            case WM_KEYDOWN:
                switch (wParam)
                {
                    case 19:
                        if (!m_paused)
                        {
                            SetPause(1);
                            return 0;
                        }
                        SetPause(0);
                        return 0;
                    case 27:
                        if (m_sequenceTimer > 0)
                            m_sequenceTimer = 0;
                        if (!m_escapeBlocked && !m_mode)
                        {
                            if (!m_slots[0].iface
                                || m_slots[0].iface->FindEntityByName(g_dialogTerminalCheckName, 0) <= 0)
                            {
                                m_questCheckPending = 1;
                                m_state = 1;
                                if (g_menuEsc)
                                {
                                    strcpy(m_menuName, g_menuEsc);
                                    strcpy(m_subName, g_defaultSubName);
                                    if (!_strcmpi(m_menuName, g_menuCinema))
                                    {
                                        m_forceInterfaceReload = 1;
                                        m_cinemaMenu = 1;
                                        unk_988 = 0;
                                    }
                                }
                            }
                        }
                        return 0;
                    default:
                        switch (g_controls.Find(0, wParam))
                        {
                            case 20:
                                if (m_mode != 1 && m_mode != 2)
                                {
                                    m_questCheckPending = 1;
                                    m_state = 1;
                                    if (g_menuStatus)
                                    {
                                        strcpy(m_menuName, g_menuStatus);
                                        strcpy(m_subName, g_defaultSubName);
                                        if (!_strcmpi(m_menuName, g_menuCinema))
                                        {
                                            m_forceInterfaceReload = 1;
                                            m_cinemaMenu = 1;
                                            unk_988 = 0;
                                        }
                                    }
                                }
                                break;
                            case 22:
                            {
                                if (m_mode)
                                    break;
                                if (!strlen(m_slots[0].name)
                                    || m_slots[0].iface->FindEntityByName(g_dialogTerminalQuickSaveCheckName, 0) > 0)
                                    return 0;
                                m_api->DestroyCore(m_slots[1].handle);
                                m_slots[1].handle = m_api->CreateCore(0);
                                if (m_slots[1].handle > 0)
                                {
                                    m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(m_slots[1].handle);
                                    strcpy(m_slots[1].name, g_emptySlotName);
                                }
                                g_loadingFrame = 0;
                                if (g_quickSaveImagePath)
                                {
                                    int tex = m_renderer->LoadSprite(g_quickSaveImagePath);
                                    if (tex >= 0)
                                    {
                                        RECT src;
                                        RECT rc;
                                        m_renderer->GetSpriteRect(tex, &src);
                                        LONG right = src.right;
                                        rc.left = src.left;
                                        rc.top = src.top;
                                        rc.right = right;
                                        rc.bottom = src.bottom;
                                        OffsetRect(&rc, 5, 5);
                                        m_renderer->DrawSpriteBlend(0, -1, tex, &rc, &src, 0);
                                        m_renderer->ReleaseSprite(tex);
                                    }
                                }
                                SaveGame(g_quickSavePath);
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
                                    m_renderer->DrawSpriteBlend(0, m_screenTexture, -2, (RECT *)fullRect,
                                                                (RECT *)fullRect, 0);
                                if (m_screenTexture < 0)
                                    break;
                                int iconRect[4];
                                iconRect[0] = 0;
                                iconRect[1] = 0;
                                iconRect[2] = 116;
                                iconRect[3] = 89;
                                int iconTexture = m_renderer->CreateSprite((RECT *)iconRect);
                                RECT uvRect;
                                m_renderer->GetSpriteRect(m_screenTexture, &uvRect);
                                m_renderer->DrawSpriteBlend(0, iconTexture, m_screenTexture, (RECT *)iconRect, &uvRect,
                                                            0);
                                m_renderer->SaveScreenTga(iconTexture, g_quickSaveThumbnailPath);
                                m_renderer->ReleaseSprite(iconTexture);
                                break;
                            }
                            case 23:
                                m_api->DestroyCore(m_slots[1].handle);
                                m_slots[1].handle = m_api->CreateCore(0);
                                if (m_slots[1].handle > 0)
                                {
                                    m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(m_slots[1].handle);
                                    strcpy(m_slots[1].name, g_loadSlotName);
                                }
                                LoadGame(g_quickSaveLoadPath);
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
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// ---------------------------------------------------------------------------
// 0x10006750 . 0x10006F30.
// ---------------------------------------------------------------------------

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
            RECT rc;
            rc.left = src.left;
            rc.top = src.top;
            rc.right = src.right;
            rc.bottom = src.bottom;
            int screenSize[2];
            m_api->GetScreenSize(screenSize);
            OffsetRect(&rc, (screenSize[0] - src.right) / 2, (screenSize[1] - src.bottom) / 2);
            m_renderer->DrawSpriteBlend(0, -2, texture, &rc, &src, 0);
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
    wsprintfA(fileName, g_characterFilePattern);
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == (HANDLE)-1)
        return 0;
    wsprintfA(fileName, g_characterFilePathFormat, findData.cFileName);
    HANDLE hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    DWORD fileSize = GetFileSize(hFile, 0);
    CloseHandle(hFile);
    m_playerCount = 1;
    while (FindNextFileA(hFind, &findData))
        ++m_playerCount;
    FindClose(hFind);
    CORE_PLAYER_SAVE *buf = (CORE_PLAYER_SAVE *)malloc(fileSize);
    if (!buf)
        return 0;
    m_players = (CORE_PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
        return 0;
    DWORD read;
    for (int i = 0; i < m_playerCount; ++i)
    {
        wsprintfA(fileName, g_characterFilePatternAlt);
        if (i == 0)
            hFind = FindFirstFileA(fileName, &findData);
        else
            FindNextFileA(hFind, &findData);
        CORE_PLAYER *p = new CORE_PLAYER;
        m_players[i] = p;
        if (!p)
        {
            for (int j = 0; j < i; ++j)
            {
                if (m_players[j])
                    delete m_players[j];
            }
            FindClose(hFind);
            free(buf);
            return 0;
        }
        wsprintfA(fileName, g_characterFilePathFormatAlt, findData.cFileName);
        HANDLE f = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        ReadFile(f, buf, fileSize, &read, 0);
        CloseHandle(f);
        m_players[i]->LoadFromBuffer(buf);
        CORE_PLAYER *current = m_players[i];
        if (current->m_profile.isPlayer == 1)
        {
            m_selectedPlayer = i;
            m_prevLocation = current->m_profile.location;
            m_prevLocation.type = 0;
            CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
            CORE_PLAYER *envPlayer = m_players[i];
            if (env)
                envPlayer->m_block.flags = env->flags;
            if (envPlayer->m_block.flags & 4)
                envPlayer->m_profile.freeSkillPoints = 5;
            else if (envPlayer->m_block.flags & 8)
                envPlayer->m_profile.freeSkillPoints = 4;
            else
                envPlayer->m_profile.freeSkillPoints = 3;
        }
        m_players[i]->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        CORE_PLAYER *metaPlayer = m_players[i];
        metaPlayer->m_pMarqueStates = &g_marqueStates[0];
        metaPlayer->m_pWorldTable = &g_worldTable.count;
        int len = (int)strlen(findData.cFileName) + 1;
        if (len > 32)
            len = 32;
        CORE_PLAYER *namePlayer = m_players[i];
        memcpy(namePlayer->m_profile.name, findData.cFileName, len);
        namePlayer->m_profile.name[len - 5] = 0;
        wsprintfA(fileName, g_shipModelPathFormat, namePlayer->m_profile.shipName);
        HANDLE ship = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (ship != (HANDLE)-1)
        {
            ReadFile(ship, &len, 4u, &read, 0);
            ReadFile(ship, &m_players[i]->m_ship, 0x2F0u, &read, 0);
            ReadFile(ship, &m_players[i]->m_shipSkills, 0x24u, &read, 0);
            CloseHandle(ship);
        }
        m_players[i]->UpdateExperience(0);
        m_players[i]->m_date.Set(1601, 6, 12, 17, 0);
        CORE_PLAYER *savedPlayer = m_players[i];
        savedPlayer->m_state = 3;
        if (savedPlayer->m_profile.isPlayer == 1)
            savedPlayer->m_shipSkills.unk_000[2] = 5;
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
            int locType = m_location.type;
            p->m_profile.location = m_location;
            if (locType >= 3 && (locType <= 6 || locType == 8))
                p->m_profile.location.type = 2;
        }
    }
    for (int si = 0; si < 6; ++si)
    {
        CORE_PLAYER *p = selected->m_slots[si];
        if (p)
        {
            int locType = m_location.type;
            p->m_profile.location = m_location;
            if (locType >= 3 && (locType <= 6 || locType == 8))
                p->m_profile.location.type = 2;
        }
    }
    return 1;
}

int LCORE::LoadWorldTables()
{
    CORE_IDF idf;
    if (!idf.Open(g_goodsIdfPath))
        return 0;
    int count = (int)idf.m_recordCount;
    for (int i = 0; i < count; ++i)
    {
        const char *value = idf.GetField(i, g_idfNameFieldGoods);
        if (value)
            strcpy(&g_goodsNames[i][0], value);
    }
    idf.Close();
    if (!idf.Open(g_itemsIdfPath))
        return 0;
    count = (int)idf.m_recordCount;
    for (int j = 0; j < count; ++j)
    {
        const char *value = idf.GetField(j, g_idfNameFieldItems);
        if (value)
            strcpy(&g_itemNames[j][0], value);
    }
    idf.Close();
    if (!idf.Open(g_islandsIdfPath))
        return 0;
    g_worldTable.count = idf.m_recordCount;
    if ((int)g_worldTable.count >= 64)
        g_worldTable.count = 64;
    for (int k = 0; k < (int)g_worldTable.count; ++k)
    {
        const char *value = idf.GetField(k, g_idfNationField);
        if (value)
            g_worldTable.islands[k].nation = atoi(value);
        else
            g_worldTable.islands[k].nation = 0;
        const char *name = idf.GetField(k, g_idfNameFieldIslands);
        if (name)
            strcpy(g_worldTable.islands[k].name, name);
        else
            strcpy(g_worldTable.islands[k].name, g_unknownIslandName);
    }
    idf.Close();
    return 1;
}
