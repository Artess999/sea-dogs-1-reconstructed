#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "CORE.h"
#include "camera.h"
#include "log.h"
#include "quest_record.h"

static int CoreStrLen(const char *text)
{
    return (int)strlen(text);
}

static __inline void ShowScreenSprite(LCORE *self)
{
    int screen[2];
    self->m_api->GetScreenSize(screen);
    RECT fullRect;
    fullRect.left = 0;
    fullRect.right = screen[0];
    fullRect.top = 0;
    fullRect.bottom = screen[1];
    if (self->m_screenTexture >= 0)
    {
        self->m_renderer->ReleaseSprite(self->m_screenTexture);
        self->m_screenTexture = INVALID_TEXTURE;
    }
    self->m_screenTexture = self->m_renderer->CreateSprite(&fullRect);
    if (self->m_screenTexture >= 0)
        self->m_renderer->DrawSpriteBlend(0, self->m_screenTexture, -2, &fullRect, &fullRect, 0);
}

static __inline void ShowLoadingScreen(LCORE *self, char *path)
{
    int texture;
    RECT rect;
    RECT src;
    LONG rightEdge;
    texture = self->m_renderer->LoadSprite(path);
    if (texture >= 0)
    {
        self->m_renderer->GetSpriteRect(texture, &src);
        rightEdge = src.right;
        rect.left = src.left;
        rect.top = src.top;
        rect.right = rightEdge;
        rect.bottom = src.bottom;
        OffsetRect(&rect, 5, 5);
        self->m_renderer->DrawSpriteBlend(0, -1, texture, &rect, &src, 0);
        self->m_renderer->ReleaseSprite(texture);
    }
}

int LCORE::LoadInterface(char *logic_name, char *sub_name)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 1);
        if (m_paused)
            SetPause(0);
        ENGINE_CONFIG view;
        view.changeFlags = 16;
        view.clearScreen = 1;
        m_api->ChangeMode(&view, 0);
        try
        {
            m_audio->ControlSound(SOUND_ID_ALL, 0);
        }
        catch (int exceptionCode)
        {
            g_log->AppendTrace((void *)exceptionCode);
            g_log->AppendTrace((void *)g_soundName);
            throw 0;
        }
        catch (...)
        {
            g_log->AppendTrace((void *)g_soundName);
            throw;
        }
        m_previousMode = m_mode;
        m_previousViewMode = m_api->GetCursorState(0);
        m_mode = LCORE_MODE_INTERFACE;
        if (_strcmpi(logic_name, "cinema") == 0)
        {
            m_api->SetupCursor(2, 0);
            m_audio->ControlMusic(0);
        }
        else
            m_api->SetupCursor(3, 0);
        VAPI *iface = m_slots[m_mode].iface;
        ShowScreenSprite(this);
        if (!m_forceInterfaceReload && !strcmp(m_slots[m_mode].name, logic_name))
        {
            m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_NONE);
            VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_CORE_SPAWN_PLAYER_ENTITY, iface->GetSelectedEntityId(), 0, "l",
                                        m_subPlayer);
            VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_ENGINE_DEACTIVATE_INTERFACE, iface->GetSelectedEntityId(), 0, "l",
                                        1);
            if (sub_name)
            {
                VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_ENGINE_SET_DATA, iface->GetSelectedEntityId(), 0, "s",
                                            CoreStrLen(sub_name) + 1, sub_name);
            }
            m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
            m_api->SetFrameFlags(4);
            VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 0);
            m_audio->SetMasterVolume(1.0f);
            return 1;
        }
        m_forceInterfaceReload = 0;
        g_loadingFrame = 0;
        if (g_loadingScreenPath)
            ShowLoadingScreen(this, g_loadingScreenPath);
        m_api->DestroyCore(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->CreateCore(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
        if (!m_slots[m_mode].iface)
            return 0;
        iface = m_slots[m_mode].iface;
        strcpy(m_slots[m_mode].name, logic_name);
        int renderSize[2];
        m_api->GetScreenSize(renderSize);
        m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_NONE);
        ENGINE_CAMERA_RECORD camera;
        CORE_UI_NODE *node;
        RECT screenBounds;
        screenBounds.left = 0;
        screenBounds.top = 0;
        screenBounds.right = renderSize[0];
        screenBounds.bottom = renderSize[1];
        camera.m_flags = 9;
        camera.m_rect.left = screenBounds.left;
        camera.m_rect.top = screenBounds.top;
        camera.m_rect.right = screenBounds.right;
        camera.m_rect.bottom = screenBounds.bottom;
        camera.m_fov = 1.2f;
        int windowId = iface->AddCamera(&camera);
        m_slots[m_mode].window = iface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        iface->SetControlledEntity(m_slots[m_mode].window);
        node = (CORE_UI_NODE *)iface->GetEntity(m_slots[m_mode].window);
        if (node && m_selectedPlayer >= 0)
            node->m_owner = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_NAVIGATOR_SET_VIEWPORT, m_slots[m_mode].window, 0, "l", windowId);
        VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_CORE_SPAWN_PLAYER_ENTITY, iface->GetSelectedEntityId(), 0, "l",
                                    m_subPlayer);
        if (sub_name)
            VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_ENGINE_SET_DATA, m_slots[m_mode].window, 0, "s",
                                        CoreStrLen(sub_name) + 1, sub_name);
        VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_ENGINE_DEACTIVATE_INTERFACE, iface->GetSelectedEntityId(), 0, "l", 1);
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 0);
        m_audio->SetMasterVolume(1.0f);
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreLoadInterfaceName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreLoadInterfaceName);
        throw;
    }
}

int LCORE::LoadMain(char *logic_name, char *sub_name)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 1);
        ENGINE_CONFIG *settings;
        if (m_selectedPlayer >= 0)
        {
            m_players[m_selectedPlayer]->m_pointers.m_stateFlags = 0;
            settings = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if (settings)
                m_players[m_selectedPlayer]->m_block.m_flags = settings->languageMask;
        }
        m_previousMode = m_mode;
        ENGINE_CONFIG view;
        view.changeFlags = 16;
        view.clearScreen = 0;
        m_api->ChangeMode(&view, 0);
        m_audio->ControlSound(SOUND_ID_ALL, 0);
        if (m_musicPending)
        {
            m_audio->PlaySoundByName(m_musicName, 0, 0);
            m_musicPending = 0;
        }
        if (m_screenTexture >= 0)
        {
            m_renderer->ReleaseSprite(m_screenTexture);
            m_screenTexture = INVALID_TEXTURE;
        }
        m_mode = LCORE_MODE_MAIN;
        m_api->SetupCursor(3, 0);
        VAPI *coreInterface = m_slots[m_mode].iface;
        settings = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (settings->antialiasModeBytes[0] & 1)
            m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
        g_loadingFrame = 0;
        if (g_loadingScreenPathMain)
        {
            int tex = m_renderer->LoadSprite(g_loadingScreenPathMain);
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
        m_api->DestroyCore(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->CreateCore(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
        if (!m_slots[m_mode].iface)
            return 0;
        coreInterface = m_slots[m_mode].iface;
        int shaderWidget = coreInterface->CreateEntityDefault("shader", 512, 0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_ENGINE_SET_PARAMETER, shaderWidget, 0, "lll", 1, 1,
                                            2000);
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.m_location;
        strcpy(m_slots[m_mode].name, logic_name);
        m_slots[m_mode].window = coreInterface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        coreInterface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(m_slots[m_mode].window);
        if (coreNode && m_selectedPlayer >= 0)
            coreNode->m_owner = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_ENGINE_SET_DATA, coreInterface->GetSelectedEntityId(), 0,
                                            0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_CORE_SET_PREVIOUS_LOCATION, m_slots[m_mode].window, 0,
                                            "s", sizeof(m_prevLocation), &m_prevLocation);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_CORE_LOAD_LOCATION, m_slots[m_mode].window, 0, "s",
                                            sizeof(m_location), &m_location);
        if (m_interfaceDataSize > 0)
            VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_CORE_SET_INTERFACE_DATA, m_slots[m_mode].window, 0,
                                                "s", m_interfaceDataSize, m_interfaceData);
        m_interfaceDataSize = 0;
        if (m_interfaceData)
            free(m_interfaceData);
        m_interfaceData = 0;
        if (m_questCheckPending)
        {
            g_action.SetInterface(m_slots[0].iface, 5000);
            do
            {
                m_questAdvanced = 0;
                CheckQuests();
            } while (m_questAdvanced);
            m_questCheckPending = 0;
        }
        LoadCharacters();
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_ENGINE_DEACTIVATE_INTERFACE,
                                            coreInterface->GetSelectedEntityId(), 0, "l", 1);
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        g_action.SetInterface(m_slots[0].iface, 5000);
        char locationDisplay[260];
        GetLocationText(&m_location, locationDisplay);
        wsprintfA(NewFileName, "%s", locationDisplay);
        g_action.LogMessage((int)m_slots[0].iface, NewFileName);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 0);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreLoadMainName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreLoadMainName);
        throw;
    }
    return 1;
}

int LCORE::LoadSublevel(char *logic_name, PLAYER *sub_PTR)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 1);
        ENGINE_CONFIG view;
        view.changeFlags = 16;
        view.clearScreen = 0;
        m_api->ChangeMode(&view, 0);
        m_previousMode = m_mode;
        m_audio->ControlSound(SOUND_ID_ALL, 0);
        m_audio->ControlMusic(0);
        if (m_musicPending)
        {
            m_audio->PlaySoundByName(m_musicName, 0, 0);
            m_musicPending = 0;
        }
        m_mode = LCORE_MODE_SUBLEVEL;
        m_api->SetupCursor(2, 0);
        VAPI *coreInterface = m_slots[m_mode].iface;
        ENGINE_CONFIG *settings = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (settings->antialiasModeBytes[0] & 1)
            m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
        g_loadingFrame = 0;
        if (g_loadingScreenPathSublevel)
        {
            int tex = m_renderer->LoadSprite(g_loadingScreenPathSublevel);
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
        m_api->DestroyCore(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->CreateCore(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
        if (!m_slots[m_mode].iface)
            return 0;
        coreInterface = m_slots[m_mode].iface;
        strcpy(m_slots[m_mode].name, logic_name);
        int shaderWidget = coreInterface->CreateEntityDefault("shader", 512, 0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_ENGINE_SET_PARAMETER, shaderWidget, 0, "lll", 1, 1,
                                            5000);
        m_slots[m_mode].window = coreInterface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        coreInterface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(m_slots[m_mode].window);
        if (coreNode && m_selectedPlayer >= 0)
            coreNode->m_owner = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, MSG_ENGINE_SET_DATA, coreInterface->GetSelectedEntityId(), 0,
                                            0);
        coreInterface = m_slots[m_mode].iface;
        int resultNodeHandle = (int)VAPI_SEND_MESSAGE_OF(coreInterface)(
            coreInterface, MSG_CORE_SPAWN_PLAYER_ENTITY, coreInterface->GetSelectedEntityId(), 0, "l", sub_PTR);
        coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(resultNodeHandle);
        if (coreNode && m_selectedPlayer >= 0)
        {
            coreNode->m_owner = m_players[m_selectedPlayer];
        }
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_LOADING, 2, 0, "l", 0);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreLoadSublevelName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreLoadSublevelName);
        throw;
    }
    return 1;
}

static int PlayerLocationMatches(LCORE *core, int i)
{
    if (i < 0 || i >= core->m_playerCount)
        return 0;
    if (core->m_players[i]->m_profile.m_location.m_type == PLAYER_LOCATION_TYPE_VOID)
        return 0;
    if (core->m_location.m_type != core->m_players[i]->m_profile.m_location.m_type)
        return 0;
    if (_strcmpi(core->m_location.m_name, core->m_players[i]->m_profile.m_location.m_name))
        return 0;
    return 1;
}

int LCORE::LoadCharacters()
{
    float zeroArgBlock[3] = {0.0f, 0.0f, 0.0f};
    int playerIdx;
    ENGINE_CAMERA_RECORD *worldInfo;
    int eventId;
    int playerFlag;
    VAPI *iface;
    CORE_UI_NODE *uiNode;
    CORE_UI_NODE *worldNode;
    try
    {
        CheckMarques();
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.m_location;
        iface = m_slots[m_mode].iface;
        for (playerIdx = 0; playerIdx < m_playerCount; ++playerIdx)
        {
            if (m_players[playerIdx])
            {
                m_players[playerIdx]->m_ship.m_goods[0] = 0;
                m_players[playerIdx]->m_ship.m_goods[1] = 0;
                m_players[playerIdx]->m_ship.m_goods[2] = 0;
            }
        }
        if (!m_loadedLandWorld)
        {
            if (!m_loadedSeaWorld)
            {
                for (playerIdx = 0; playerIdx < m_playerCount; ++playerIdx)
                {
                    if (!m_players[playerIdx])
                    {
                        continue;
                    }
                    playerFlag = m_players[playerIdx]->m_profile.m_flags & 1;
                    if (playerFlag)
                    {
                        m_players[playerIdx]->m_state = 3;
                        m_players[playerIdx]->m_ship.m_hullCur = m_players[playerIdx]->m_ship.m_hullMax;
                        m_players[playerIdx]->m_ship.m_hullRatio = 1.0f;
                        m_players[playerIdx]->m_ship.m_crewCur = m_players[playerIdx]->m_ship.m_crewMax;
                        m_players[playerIdx]->m_ship.m_crewRatio = 1.0f;
                    }
                    if ((m_players[playerIdx]->m_state & 1) == 0 || (m_players[playerIdx]->m_state & 2) == 0)
                    {
                        m_players[playerIdx]->m_state = 0;
                        continue;
                    }
                    if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer]->FindChildSlot(m_players[playerIdx]) >= 0)
                        continue;
                    if (!PlayerLocationMatches(this, playerIdx))
                        continue;
                    eventId = (int)iface->Send_Message(MSG_CORE_SPAWN_PLAYER_ENTITY, iface->GetSelectedEntityId(), 0,
                                                       "l", m_players[playerIdx]);
                    m_players[playerIdx]->SetNodeHandle(eventId);
                    uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                    if (uiNode)
                    {
                        uiNode->m_owner = m_players[playerIdx];
                        iface->Send_Message(MSG_CORE_BIND_CHARACTER_NODE, iface->GetSelectedEntityId(), 0, "lss",
                                            uiNode->m_owner->GetNodeHandle(), sizeof(zeroArgBlock), zeroArgBlock,
                                            sizeof(zeroArgBlock), zeroArgBlock);
                    }
                }
                iface->Send_Message(MSG_NAVIGATOR_UPDATE_COMBAT, iface->GetSelectedEntityId(), m_id, "s",
                                    sizeof(zeroArgBlock), zeroArgBlock);
                return 1;
            }
        }
        if (m_loadedSeaWorld)
        {
            CORE_UI_NODE *coreDataNode;
            CORE_UI_NODE *coordinatorNode;
            iface->Send_Message(MSG_NAVIGATOR_START_COMBAT, iface->FindEntityByName("navigator", 0), 0, 0);
            m_loadedSeaWorld = 0;
            for (playerIdx = 0; playerIdx < g_coreTable.count; ++playerIdx)
            {
                if (!g_coreTable.chars[playerIdx].player)
                    continue;
                eventId = (int)iface->Send_Message(MSG_CORE_SPAWN_PLAYER_ENTITY, iface->GetSelectedEntityId(), 0, "l",
                                                   g_coreTable.chars[playerIdx].player);
                g_coreTable.chars[playerIdx].player->SetNodeHandle(eventId);
                uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                if (!uiNode)
                    continue;
                uiNode->m_owner = g_coreTable.chars[playerIdx].player;
                uiNode->m_owner->SetNameTables(g_goodsNames, g_itemNames);
                g_coreTable.chars[playerIdx].player->m_pointers.m_pMarqueStates = &g_marqueStates[0];
                g_coreTable.chars[playerIdx].player->m_pointers.m_pWorldTable = &g_worldTable.count;
                iface->Send_Message(MSG_CORE_BIND_CHARACTER_NODE, iface->GetSelectedEntityId(), 0, "lss",
                                    g_coreTable.chars[playerIdx].player->GetNodeHandle(), sizeof(zeroArgBlock),
                                    zeroArgBlock, sizeof(zeroArgBlock), zeroArgBlock);
                iface->Send_Message(MSG_ENGINE_SET_DATA, eventId, 0, "f", 0);
                coreDataNode = uiNode;
                memcpy(coreDataNode->data, g_coreTable.chars[playerIdx].data,
                       sizeof(g_coreTable.chars[playerIdx].data));
                coreDataNode->m_bits[0] = coreDataNode->data[9];
                coreDataNode->m_bits[1] = coreDataNode->data[10];
                coreDataNode->m_bits[2] = coreDataNode->data[11];
                coreDataNode->m_bits[3] = coreDataNode->data[12];
                coreDataNode->m_bits[4] = coreDataNode->data[13];
                coreDataNode->m_bits[5] = coreDataNode->data[14];
            }
            for (playerIdx = 0; playerIdx < g_coreTable.count; ++playerIdx)
            {
                if (g_coreTable.chars[playerIdx].player)
                {
                    iface->Send_Message(MSG_ENGINE_REFRESH_ENTITY, g_coreTable.chars[playerIdx].player->GetNodeHandle(),
                                        0, 0);
                }
            }
            iface->Send_Message(MSG_NAVIGATOR_UPDATE_COMBAT, iface->GetSelectedEntityId(), m_id, "s",
                                sizeof(zeroArgBlock), zeroArgBlock);
            iface->SetCameraVectors(0, &g_coreTable.world.m_vecA, &g_coreTable.world.m_vecB);
            worldInfo = (ENGINE_CAMERA_RECORD *)iface->GetCamera(0);
            if (worldInfo)
            {
                worldNode = (CORE_UI_NODE *)iface->GetEntity(worldInfo->m_entityA);
                if (worldNode)
                {
                    worldNode->m_bits[0] = g_coreTable.world.m_vecA.bits[0];
                    worldNode->m_bits[1] = g_coreTable.world.m_vecA.bits[1];
                    worldNode->m_bits[2] = g_coreTable.world.m_vecA.bits[2];
                    worldNode->m_bits[3] = g_coreTable.world.m_vecB.bits[0];
                    worldNode->m_bits[4] = g_coreTable.world.m_vecB.bits[1];
                    worldNode->m_bits[5] = g_coreTable.world.m_vecB.bits[2];
                }
            }
            if (g_coreTable.hasCoordData)
            {
                coordinatorNode = (CORE_UI_NODE *)iface->GetEntity(iface->FindEntityByName("coordinator", 0));
                if (coordinatorNode)
                {
                    memcpy(((COORDINATOR *)coordinatorNode)->GetData(), g_coreTable.coordData,
                           sizeof(g_coreTable.coordData));
                    iface->Send_Message(MSG_ENGINE_REFRESH_ENTITY, coordinatorNode->m_id, 0, 0);
                }
            }
            iface->Send_Message(MSG_ENGINE_REFRESH_ENTITY, iface->FindEntityByName("plane", 0), 0, 0);
            return 1;
        }
        if (m_loadedLandWorld)
        {
            CORE_UI_NODE *branchTemp;
            m_loadedLandWorld = 0;
            for (playerIdx = 0; playerIdx < g_townRecordCount; ++playerIdx)
            {
                if (!g_townRecords[playerIdx].active)
                    continue;
                eventId = (int)iface->Send_Message(MSG_CORE_SPAWN_PLAYER_ENTITY, iface->GetSelectedEntityId(), 0, "l",
                                                   g_townRecords[playerIdx].player);
                g_townRecords[playerIdx].player->SetNodeHandle(eventId);
                uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                if (!uiNode)
                    continue;
                uiNode->m_owner = g_townRecords[playerIdx].player;
                iface->Send_Message(MSG_CORE_BIND_CHARACTER_NODE, iface->GetSelectedEntityId(), 0, "lss",
                                    uiNode->m_owner->GetNodeHandle(), sizeof(zeroArgBlock), zeroArgBlock,
                                    sizeof(zeroArgBlock), zeroArgBlock);
                iface->Send_Message(MSG_ENGINE_SET_DATA, eventId, 0, "f", 0);
                branchTemp = uiNode;
                memcpy(branchTemp->data, g_townRecords[playerIdx].data, sizeof(g_townRecords[playerIdx].data));
                iface->Send_Message(MSG_ENGINE_REFRESH_ENTITY, eventId, 0, 0);
            }
            iface->Send_Message(MSG_NAVIGATOR_UPDATE_COMBAT, iface->GetSelectedEntityId(), m_id, "s",
                                sizeof(zeroArgBlock), zeroArgBlock);
            iface->SetCameraVectors(0, &g_townWorldBlock.m_vecA, &g_townWorldBlock.m_vecB);
            worldInfo = (ENGINE_CAMERA_RECORD *)iface->GetCamera(0);
            if (worldInfo)
            {
                worldNode = (CORE_UI_NODE *)iface->GetEntity(worldInfo->m_entityA);
                if (worldNode)
                {
                    worldNode->m_bits[0] = g_townWorldBlock.m_vecA.bits[0];
                    worldNode->m_bits[1] = g_townWorldBlock.m_vecA.bits[1];
                    worldNode->m_bits[2] = g_townWorldBlock.m_vecA.bits[2];
                    worldNode->m_bits[3] = g_townWorldBlock.m_vecB.bits[0];
                    worldNode->m_bits[4] = g_townWorldBlock.m_vecB.bits[1];
                    worldNode->m_bits[5] = g_townWorldBlock.m_vecB.bits[2];
                }
            }
            return 1;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreLoadCharactersName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreLoadCharactersName);
        throw;
    }
    return 1;
}


int LCORE::OpenDialogTerminal(PLAYER *player)
{
    VAPI *iface = m_slots[m_mode].iface;
    if (m_selectedPlayer < 0)
        return 0;
    int playerIndex = -1;
    for (int i = 0; i < m_playerCount; ++i)
    {
        if (player == m_players[i])
        {
            playerIndex = i;
            break;
        }
    }
    if (playerIndex < 0)
        return 0;
    if (iface->FindEntityByName("dialog_terminal", 0) > 0)
        return 0;
    m_dialogWindow = iface->CreateEntityDefault("dialog_terminal", 512, 0);
    VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_ENGINE_STOP_LAYER, 0, 0, 0);
    wsprintfA(NewFileName, "resource\\dialogs\\%s_%s", m_players[playerIndex]->m_profile.m_name,
              m_players[playerIndex]->m_profile.m_dialogFile);
    NewFileName[strlen(NewFileName) - 2] = 0;
    if (VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_DIALOG_TERMINAL_LOAD_FILE, m_dialogWindow, m_id, "s",
                                    strlen(NewFileName) + 1, NewFileName))
    {
        if (m_dialogWindow > 0)
            VAPI_SEND_COMMAND_OF(iface)(iface, MSG_ENGINE_DELETE_ENTITY, 0, m_dialogWindow, 0);
        m_dialogWindow = -1;
        return 0;
    }
    VAPI_SEND_MESSAGE_OF(iface)(iface, MSG_DIALOG_TERMINAL_ACTIVATE, m_dialogWindow, m_id, "l", 0);
    m_api->SetupCursor(1, 0);
    m_audio->PlaySoundByName(m_players[playerIndex]->m_profile.m_name, 0, 0);
    return 1;
}


int LCORE::LoadQuest(const char *name, int loadAction)
{
    if (m_scriptCount >= CORE_SCRIPT_CAPACITY)
        return 0;
    CORE_SCRIPT *newScript = new CORE_SCRIPT;
    CORE_SCRIPT *script = newScript ? newScript : 0;
    m_scripts[m_scriptCount] = script;
    if (!m_scripts[m_scriptCount])
        return 0;
    m_scripts[m_scriptCount]->SetBasePath("resource\\quests");
    if (!m_scripts[m_scriptCount]->Open(name))
    {
        CORE_SCRIPT *failedScript = m_scripts[m_scriptCount];
        if (failedScript)
        {
            failedScript->FreeBuffer();
            delete failedScript;
        }
        return 0;
    }
    m_scripts[m_scriptCount]->LoadRecord(0);
    int newCount = m_scriptCount + 1;
    m_scriptCount = newCount;
    if (loadAction)
    {
        for (int i = 0; i < m_scriptCount; ++i)
        {
            if (!_strcmpi(m_scripts[i]->m_fileName, name))
            {
                if (i >= 0)
                    g_action.LoadAction(m_slots[0].iface, m_scripts[i]->m_recCommand);
                break;
            }
        }
    }
    return 1;
}

int LCORE::AdvanceStoryLine(long sl_index)
{
    try
    {
        if (sl_index < 0 || sl_index >= m_scriptCount)
            return 0;
        if (!m_scripts[sl_index]->m_isOpen)
            return 0;
        CORE_Trace(this, "Check Ok");
        int cur = m_scripts[sl_index]->GetCurrentRecord();
        char name[MAX_PATH];
        name[0] = 0;
        if (cur < (int)m_scripts[sl_index]->m_recordCount)
            strcpy(name, m_scripts[sl_index]->m_recNext);
        cur++;
        if (cur >= (int)m_scripts[sl_index]->m_recordCount)
        {
            m_scripts[sl_index]->m_currentRecord = (int)m_scripts[sl_index]->m_recordCount - 1;
            cur = m_scripts[sl_index]->m_currentRecord;
            m_scripts[sl_index]->LoadRecord(cur);
            g_action.LoadAction(m_slots[0].iface, name);
            return 1;
        }
        else
        {
            m_scripts[sl_index]->LoadRecord(cur);
            g_action.LoadAction(m_slots[0].iface, name);
            g_action.LoadAction(m_slots[0].iface, m_scripts[sl_index]->m_recCommand);
            m_questAdvanced = 1;
            CORE_Trace(this, "Story %s advanced, current quest %s ", m_scripts[sl_index]->m_fileName,
                       m_scripts[sl_index]->m_recName);
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreAdvanceStoryLineName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreAdvanceStoryLineName);
        throw;
    }
    return 1;
}


static int FindScriptByName(LCORE *core, const char *fileName)
{
    for (int i = 0; i < core->m_scriptCount; ++i)
    {
        if (!_strcmpi(core->m_scripts[i]->m_fileName, fileName))
            return i;
    }
    return -1;
}

int LCORE::SetStoryLineQuest(char *story_name, char *quest_name)
{
    int index;
    try
    {
        m_questCheckPending = 1;
        char fileName[256];
        wsprintfA(fileName, "%s.ql", story_name);
        index = FindScriptByName(this, fileName);
        if (index < 0)
            return 0;
        m_scripts[index]->LoadRecordByName(quest_name);
        int cur = m_scripts[index]->GetCurrentRecord();
        if (cur >= (int)m_scripts[index]->m_recordCount)
        {
            CORE_Trace(this, "Story %s closed", m_scripts[index]->m_fileName);
            return 1;
        }
        g_action.LoadAction(m_slots[0].iface, m_scripts[index]->m_recCommand);
        CORE_Trace(this, "Set quest %s for sl %s ", m_scripts[index]->m_recName, m_scripts[index]->m_fileName);
        if (m_questCheckPending)
        {
            g_action.SetInterface(m_slots[0].iface, 5000);
            do
            {
                m_questAdvanced = 0;
                CheckQuests();
            } while (m_questAdvanced);
            m_questCheckPending = 0;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_lcoreSetStoryLineQuestName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreSetStoryLineQuestName);
        throw;
    }
    return 1;
}

void LCORE::CheckQuests()
{
    char dataBuffer[72];
    char name[256];
    IDF idf;
    CORE_Trace(this, "-------------Quests Checking---------------");
    for (int cmd = 0; cmd < 5; ++cmd)
    {
        for (int scriptIdx = 0; scriptIdx < m_scriptCount; ++scriptIdx)
        {
            CORE_SCRIPT *script = m_scripts[scriptIdx];
            if ((int)script->m_recLength <= 0)
                continue;
            if (!script->m_isOpen)
                continue;
            const unsigned char *cursor = (const unsigned char *)script->m_recData;
            if (!cursor)
            {
                continue;
            }
            const unsigned char *recordEnd = cursor + script->m_recLength;
            unsigned char type;
            unsigned char sub;
            if (!ReadQuestRecordBytes(cursor, recordEnd, &type, sizeof(type)))
            {
                continue;
            }
            if (type != cmd)
                continue;
            CORE_Trace(this, "Story line: %s Quest: %s", script->m_fileName, script->m_recName);
            if (!ReadQuestRecordBytes(cursor, recordEnd, &sub, sizeof(sub)))
            {
                continue;
            }
            if (type == CORE_STORY_CHECK_OBTAIN)
            {
                switch (sub)
                {
                    case CORE_ACTION_ARG_RANK:
                    {
                        CORE_Trace(this, "OBTAIN Rank:");
                        dword requiredRank;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &requiredRank, sizeof(requiredRank)))
                        {
                            continue;
                        }
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.m_rankNum >= (int)requiredRank)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case CORE_ACTION_ARG_PERSON:
                    {
                        CORE_Trace(this, "OBTAIN Person:");
                        if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                        {
                            continue;
                        }
                        int playerCount = m_playerCount;
                        PLAYER **players = m_players;
                        int playerIndex = -1;
                        for (int j = 0; j < playerCount; ++j)
                        {
                            if (!strcmp(players[j]->m_profile.m_name, name))
                            {
                                playerIndex = j;
                                break;
                            }
                        }
                        if (playerIndex >= 0 && playerIndex != m_selectedPlayer
                            && m_players[m_selectedPlayer]->FindChild(m_players[playerIndex]) >= 0)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case CORE_ACTION_ARG_OFFICER_RANK:
                    {
                        CORE_Trace(this, "OBTAIN Officer:");
                        int slot;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &slot, sizeof(slot)))
                        {
                            continue;
                        }
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (slot >= 0 && slot < PLAYER_SLOT_CAPACITY && cur->m_slotBlock.m_slots[slot])
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case CORE_ACTION_ARG_REPUTATION:
                    {
                        CORE_Trace(this, "OBTAIN Reputation:");
                        dword requiredReputation;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &requiredReputation, sizeof(requiredReputation)))
                        {
                            continue;
                        }
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.m_reputation >= (int)requiredReputation)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case CORE_ACTION_ARG_ITEM:
                    {
                        CORE_Trace(this, "OBTAIN Item:");
                        if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                        {
                            continue;
                        }
                        PLAYER *cur = m_players[m_selectedPlayer];
                        int need;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &need, sizeof(need)))
                        {
                            continue;
                        }
                        int have = cur->GetItem(name);
                        if (have >= need && have)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case CORE_ACTION_ARG_GOODS:
                    {
                        CORE_Trace(this, "OBTAIN Goods:");
                        if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                        {
                            continue;
                        }
                        PLAYER *cur = m_players[m_selectedPlayer];
                        int need;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &need, sizeof(need)))
                        {
                            continue;
                        }
                        int have = cur->GetGoods(name);
                        if (have >= need && have)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    default:
                        break;
                }
            }
            else if (type == CORE_STORY_CHECK_KILL)
            {
                if (!sub)
                {
                    CORE_Trace(this, "KILL Person:");
                    if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                    {
                        continue;
                    }
                    int playerCount = m_playerCount;
                    PLAYER **players = m_players;
                    int playerIndex = -1;
                    for (int j = 0; j < playerCount; ++j)
                    {
                        if (!strcmp(players[j]->m_profile.m_name, name))
                        {
                            playerIndex = j;
                            break;
                        }
                    }
                    if (playerIndex >= 0 && playerIndex != m_selectedPlayer)
                    {
                        PLAYER *player = m_players[playerIndex];
                        if (!((player->m_state & 1) && (player->m_state & 2)))
                            AdvanceStoryLine(scriptIdx);
                    }
                }
            }
            else if (type == CORE_STORY_CHECK_ESCORT)
            {
                if (!sub)
                {
                    CORE_Trace(this, "ESCORT Person:");
                    if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                    {
                        continue;
                    }
                    int playerIndex = -1;
                    for (int j = 0; j < m_playerCount; ++j)
                    {
                        if (!strcmp(m_players[j]->m_profile.m_name, name))
                        {
                            playerIndex = j;
                            break;
                        }
                    }
                    if (playerIndex >= 0)
                    {
                        unsigned char tag;
                        if (!ReadQuestRecordBytes(cursor, recordEnd, &tag, sizeof(tag)))
                        {
                            continue;
                        }
                        if (tag == CORE_ACTION_ARG_LOCATION)
                        {
                            if (!QuestRecordHasBytes(cursor, recordEnd, sizeof(dword) + sizeof(dataBuffer)))
                            {
                                continue;
                            }
                            cursor += sizeof(dword);
                            memcpy(dataBuffer, cursor, sizeof(dataBuffer));
                            PLAYER *player = m_players[playerIndex];
                            if (!strcmp(player->m_profile.m_location.m_name, dataBuffer)
                                && player->m_profile.m_location.m_type != PLAYER_LOCATION_TYPE_SHIP)
                                AdvanceStoryLine(scriptIdx);
                        }
                    }
                }
            }
            else if (type == CORE_STORY_CHECK_MATCH && sub == CORE_ACTION_ARG_PLAYSIDE)
            {
                CORE_Trace(this, "MATCH:");
                if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                {
                    continue;
                }
                idf.Open("resource\\worlds\\nations.idf");
                int found = idf.FindRecord("name", name);
                idf.Close();
                if (found < 0)
                    found = 0;
                unsigned char tag;
                if (!ReadQuestRecordBytes(cursor, recordEnd, &tag, sizeof(tag)))
                {
                    continue;
                }
                if (tag)
                {
                    if (tag == CORE_ACTION_ARG_LOCATION)
                    {
                        if (!QuestRecordHasBytes(cursor, recordEnd, sizeof(dword) + sizeof(dataBuffer)))
                        {
                            continue;
                        }
                        memcpy(dataBuffer, cursor + sizeof(dword), sizeof(dataBuffer));
                        for (int nationIdx = 0; nationIdx < (int)g_worldTable.count; ++nationIdx)
                        {
                            if (!strcmp(g_worldTable.islands[nationIdx].name, dataBuffer))
                            {
                                if (g_worldTable.islands[nationIdx].nation == found)
                                    AdvanceStoryLine(scriptIdx);
                                break;
                            }
                        }
                    }
                }
                else
                {
                    if (!ReadQuestRecordString(cursor, recordEnd, name, sizeof(name)))
                    {
                        continue;
                    }
                    int playerIndex = -1;
                    for (int j = 0; j < m_playerCount; ++j)
                    {
                        if (!strcmp(m_players[j]->m_profile.m_name, name))
                        {
                            playerIndex = j;
                            break;
                        }
                    }
                    if (playerIndex >= 0 && m_players[playerIndex]->m_profile.m_nation == found)
                        AdvanceStoryLine(scriptIdx);
                }
            }
        }
    }
}

void LCORE::HandlePlayerDeath(CORE_PACKET *packet)
{
    m_questCheckPending = 1;
    if (!packet)
        return;
    PLAYER *player = 0;
    CORE_PACKET_FIELD *fields = &packet->argument;
    dword argument = fields[0].value;
    ++fields;
    switch (argument)
    {
        case ENGINE_EVENT_PLAYER_SHIP_DESTROYED:
            player = fields[0].player;
            if (player->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            {
                if (GetTickCount() & 1)
                {
                    m_questCheckPending = 1;
                    m_state = LCORE_STATE_INTERFACE;
                    if (g_menuCinemaDeathAlt)
                    {
                        strcpy(m_menuName, g_menuCinemaDeathAlt);
                        if (g_subMenuDeathAlt)
                            strcpy(m_subName, g_subMenuDeathAlt);
                        else
                            strcpy(m_subName, g_defaultSubName);
                        if (!_strcmpi(m_menuName, g_menuCinema))
                        {
                            m_forceInterfaceReload = 1;
                            m_cinemaMenu = 1;
                            m_cinemaMenuReady = 0;
                        }
                    }
                }
                else
                {
                    DWORD tickCount = GetTickCount();
                    m_questCheckPending = 1;
                    m_state = LCORE_STATE_INTERFACE;
                    if (tickCount & 2)
                    {
                        if (g_menuCinemaDeathSharkAlt)
                        {
                            strcpy(m_menuName, g_menuCinemaDeathSharkAlt);
                            if (g_subMenuDeathSharkAlt)
                                strcpy(m_subName, g_subMenuDeathSharkAlt);
                            else
                                strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                m_cinemaMenuReady = 0;
                            }
                        }
                    }
                    else
                    {
                        if (g_menuCinemaUnderwaterAlt)
                        {
                            strcpy(m_menuName, g_menuCinemaUnderwaterAlt);
                            if (g_subMenuUnderwaterAlt)
                                strcpy(m_subName, g_subMenuUnderwaterAlt);
                            else
                                strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                m_cinemaMenuReady = 0;
                            }
                        }
                    }
                }
                m_returnToMenu = 1;
                unk_330 = 1;
                m_slots[m_mode].iface->SetWatcherLimit(1);
                m_slots[0].name[0] = 0;
                if (m_slots[0].iface)
                {
                    VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, MSG_CAMERA_FOLLOW_RELEASE_LOOK,
                                                           m_slots[0].iface->FindEntityByName("camera_follow", 0), 0,
                                                           0);
                }
                m_sequenceTimer = 10000;
                return;
            }
            else
            {
                if ((player->m_profile.m_flags & 1) || m_selectedPlayer < 0)
                {
                }
                else
                {
                    m_players[m_selectedPlayer]->RemoveChild(player);
                }
            }
            break;
        case ENGINE_EVENT_BOARDING_ENDED:
            player = fields[0].player;
            if (player && player->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            {
                if (GetTickCount() & 1)
                {
                    m_questCheckPending = 1;
                    m_state = LCORE_STATE_INTERFACE;
                    if (g_menuCinemaDeath)
                    {
                        strcpy(m_menuName, g_menuCinemaDeath);
                        if (g_subMenuDeath)
                            strcpy(m_subName, g_subMenuDeath);
                        else
                            strcpy(m_subName, g_defaultSubName);
                        if (!_strcmpi(m_menuName, g_menuCinema))
                        {
                            m_forceInterfaceReload = 1;
                            m_cinemaMenu = 1;
                            m_cinemaMenuReady = 0;
                        }
                    }
                }
                else
                {
                    DWORD tickCount = GetTickCount();
                    m_questCheckPending = 1;
                    m_state = LCORE_STATE_INTERFACE;
                    if (tickCount & 2)
                    {
                        if (g_menuCinemaDeathShark)
                        {
                            strcpy(m_menuName, g_menuCinemaDeathShark);
                            if (g_subMenuDeathShark)
                                strcpy(m_subName, g_subMenuDeathShark);
                            else
                                strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                m_cinemaMenuReady = 0;
                            }
                        }
                    }
                    else
                    {
                        if (g_menuCinemaUnderwater)
                        {
                            strcpy(m_menuName, g_menuCinemaUnderwater);
                            if (g_subMenuUnderwater)
                                strcpy(m_subName, g_subMenuUnderwater);
                            else
                                strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                m_cinemaMenuReady = 0;
                            }
                        }
                    }
                }
                m_returnToMenu = 1;
                unk_330 = 1;
                m_slots[m_mode].iface->SetWatcherLimit(1);
                m_slots[0].name[0] = 0;
                if (m_slots[0].iface)
                {
                    VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, MSG_CAMERA_FOLLOW_RELEASE_LOOK,
                                                           m_slots[0].iface->FindEntityByName("camera_follow", 0), 0,
                                                           0);
                }
                m_sequenceTimer = 0;
                return;
            }
            else if (player)
            {
                if ((player->m_profile.m_flags & 1) || m_selectedPlayer < 0)
                {
                }
                else
                {
                    m_players[m_selectedPlayer]->RemoveChild(player);
                }
            }
            break;
    }
    if (m_questCheckPending)
    {
        g_action.SetInterface(m_slots[0].iface, 5000);
        do
        {
            m_questAdvanced = 0;
            CheckQuests();
        } while (m_questAdvanced);
        m_questCheckPending = 0;
    }
}

void LCORE::CheckMarques()
{
    if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
    {
        if (m_players[m_selectedPlayer]->GetItem("English Letter of Marque") > 0 && g_marqueStates[0] != MARQUE_LOYAL)
            m_players[m_selectedPlayer]->TakeItem("English Letter of Marque", 1);
        if (m_players[m_selectedPlayer]->GetItem("Spanish Letter of Marque") > 0 && g_marqueStates[3] != MARQUE_LOYAL)
            m_players[m_selectedPlayer]->TakeItem("Spanish Letter of Marque", 1);
        if (m_players[m_selectedPlayer]->GetItem("French Letter of Marque") > 0 && g_marqueStates[2] != MARQUE_LOYAL)
            m_players[m_selectedPlayer]->TakeItem("French Letter of Marque", 1);
    }
}
