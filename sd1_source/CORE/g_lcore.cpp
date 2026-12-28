#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "camera.h"
#include "log.h"

struct CORE_INTERFACE_DESC
{
    ENGINE_CAMERA_RECORD m_camera;  // +0x00 .. +0x60
    byte pad_061[3];                // +0x61 .. +0x63
    CORE_UI_NODE *node;             // +0x64
    dword unk_68[2];                // +0x68
    int screen[2];                  // +0x70
};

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
    RECT rc;
    RECT src;
    LONG rightEdge;
    texture = self->m_renderer->LoadSprite(path);
    if (texture >= 0)
    {
        self->m_renderer->GetSpriteRect(texture, &src);
        rightEdge = src.right;
        rc.left = src.left;
        rc.top = src.top;
        rc.right = rightEdge;
        rc.bottom = src.bottom;
        OffsetRect(&rc, 5, 5);
        self->m_renderer->DrawSpriteBlend(0, -1, texture, &rc, &src, 0);
        self->m_renderer->ReleaseSprite(texture);
    }
}

// ---------------------------------------------------------------------------
// 0x10007150: LoadInterface.
// ---------------------------------------------------------------------------

int LCORE::LoadInterface(char *logic_name, char *sub_name)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadInterfaceStart, 1);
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
        catch (int e)
        {
            g_log->AppendTrace((void *)e);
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
        m_mode = 1;
        if (_strcmpi(logic_name, g_logicCinema) == 0)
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
            VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0, g_argTypeReuseInterface,
                                        m_subPlayer);
            VAPI_SEND_MESSAGE_OF(iface)(iface, 23, iface->GetSelectedEntityId(), 0, g_argTypeReuseInterfaceReady, 1);
            if (sub_name)
            {
                VAPI_SEND_MESSAGE_OF(iface)(iface, 14, iface->GetSelectedEntityId(), 0, g_interfaceSubArgTypeReuse,
                                            CoreStrLen(sub_name) + 1, sub_name);
            }
            m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
            m_api->SetFrameFlags(4);
            VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadInterfaceEnd, 0);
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
        CORE_INTERFACE_DESC coreDesc;
        coreDesc.screen[0] = 0;
        coreDesc.screen[1] = 0;
        coreDesc.screen[0] = renderSize[0];
        coreDesc.screen[1] = renderSize[1];
        RECT screenBounds;
        screenBounds.left = 0;
        screenBounds.top = 0;
        screenBounds.right = renderSize[0];
        screenBounds.bottom = renderSize[1];
        coreDesc.m_camera.m_flags = 9;
        coreDesc.m_camera.m_rect.left = screenBounds.left;
        coreDesc.m_camera.m_rect.top = screenBounds.top;
        coreDesc.m_camera.m_rect.right = screenBounds.right;
        coreDesc.m_camera.m_rect.bottom = screenBounds.bottom;
        coreDesc.m_camera.m_fov = 1.2f;
        int windowId = iface->AddCamera(&coreDesc);
        m_slots[m_mode].window = iface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        iface->SetControlledEntity(m_slots[m_mode].window);
        coreDesc.node = (CORE_UI_NODE *)iface->GetEntity(m_slots[m_mode].window);
        if (coreDesc.node && m_selectedPlayer >= 0)
            coreDesc.node->player = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(iface)(iface, 19, m_slots[m_mode].window, 0, g_argTypeCreateInterfaceLayout, windowId);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0, g_argTypeInterfaceData, m_subPlayer);
        if (sub_name)
            VAPI_SEND_MESSAGE_OF(iface)(iface, 14, m_slots[m_mode].window, 0, g_interfaceSubArgType,
                                        CoreStrLen(sub_name) + 1, sub_name);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 23, iface->GetSelectedEntityId(), 0, g_argTypeNewInterfaceReady, 1);
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadInterfaceDone, 0);
        m_audio->SetMasterVolume(1.0f);
        return 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_lcoreLoadInterfaceName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreLoadInterfaceName);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x100078B0: LoadMain.
// ---------------------------------------------------------------------------

int LCORE::LoadMain(char *logic_name, char *sub_name)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadMainStart, 1);
        ENGINE_CONFIG *settings;
        if (m_selectedPlayer >= 0)
        {
            m_players[m_selectedPlayer]->m_stateFlags = 0;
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
        m_mode = 0;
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
        m_api->DestroyCore(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->CreateCore(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
        if (!m_slots[m_mode].iface)
            return 0;
        coreInterface = m_slots[m_mode].iface;
        int shaderWidget = coreInterface->CreateEntityDefault(g_shaderWidgetType, 512, 0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 13, shaderWidget, 0, g_shaderEventArgTypes, 1, 1, 2000);
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.m_location;
        strcpy(m_slots[m_mode].name, logic_name);
        m_slots[m_mode].window = coreInterface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        coreInterface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(m_slots[m_mode].window);
        if (coreNode && m_selectedPlayer >= 0)
            coreNode->player = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 14, coreInterface->GetSelectedEntityId(), 0, 0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 2009, m_slots[m_mode].window, 0, g_prevLocationArgType, 72,
                                            &m_prevLocation);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 3000, m_slots[m_mode].window, 0, g_locationArgType, 72,
                                            &m_location);
        if (m_interfaceDataSize > 0)
            VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 516, m_slots[m_mode].window, 0, g_interfaceDataArgType,
                                                m_interfaceDataSize, m_interfaceData);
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
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 23, coreInterface->GetSelectedEntityId(), 0,
                                            g_argTypeMainReady, 1);
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        g_action.SetInterface(m_slots[0].iface, 5000);
        char locationDisplay[260];
        GetLocationText(&m_location, locationDisplay);
        wsprintfA(NewFileName, g_locationTextFormat, locationDisplay);
        g_action.LogMessage((int)m_slots[0].iface, NewFileName);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadMainEnd, 0);
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// ---------------------------------------------------------------------------
// 0x10007F00: LoadSublevel.
// ---------------------------------------------------------------------------

int LCORE::LoadSublevel(char *logic_name, PLAYER *sub_PTR)
{
    try
    {
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadSublevelStart, 1);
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
        m_mode = 2;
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
        m_api->DestroyCore(m_slots[m_mode].handle);
        m_slots[m_mode].handle = m_api->CreateCore(0);
        if (m_slots[m_mode].handle < 0)
            return 0;
        m_slots[m_mode].iface = (VAPI *)m_api->GetCoreInterface(m_slots[m_mode].handle);
        if (!m_slots[m_mode].iface)
            return 0;
        coreInterface = m_slots[m_mode].iface;
        strcpy(m_slots[m_mode].name, logic_name);
        int shaderWidget = coreInterface->CreateEntityDefault(g_sublevelShaderWidgetType, 512, 0);
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 13, shaderWidget, 0, g_sublevelShaderEventArgTypes, 1, 1,
                                            5000);
        m_slots[m_mode].window = coreInterface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        coreInterface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(m_slots[m_mode].window);
        if (coreNode && m_selectedPlayer >= 0)
            coreNode->player = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(coreInterface)(coreInterface, 14, coreInterface->GetSelectedEntityId(), 0, 0);
        coreInterface = m_slots[m_mode].iface;
        int resultNodeHandle = (int)VAPI_SEND_MESSAGE_OF(coreInterface)(
            coreInterface, 2001, coreInterface->GetSelectedEntityId(), 0, g_argTypeSublevelNode, sub_PTR);
        coreNode = (CORE_UI_NODE *)coreInterface->GetEntity(resultNodeHandle);
        if (coreNode)
            coreNode->player = m_players[m_selectedPlayer];
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 42, 2, 0, g_argTypeLoadSublevelEnd, 0);
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// ---------------------------------------------------------------------------
// 0x100083C0: LoadCharacters.
// ---------------------------------------------------------------------------

union CORE_NODE_POINTER
{
    PLAYER *player;
    CORE_UI_NODE *node;
};

static int PlayerLocationMatches(LCORE *core, int i)
{
    if (i < 0 || i >= core->m_playerCount)
        return 0;
    if (core->m_players[i]->m_profile.m_location.m_type == 0)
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
    CORE_WORLD_STATE *worldInfo;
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
                    eventId = (int)iface->Send_Message(2001, iface->GetSelectedEntityId(), 0, g_argTypeAddCharacter,
                                                       m_players[playerIdx]);
                    m_players[playerIdx]->SetNodeHandle(eventId);
                    uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                    if (uiNode)
                    {
                        uiNode->player = m_players[playerIdx];
                        iface->Send_Message(704, iface->GetSelectedEntityId(), 0, g_characterDataArgTypes,
                                            uiNode->player->GetNodeHandle(), 12, zeroArgBlock, 12, zeroArgBlock);
                    }
                }
                iface->Send_Message(2004, iface->GetSelectedEntityId(), m_id, g_seaWorldDataArgType, 12, zeroArgBlock);
                return 1;
            }
        }
        if (m_loadedSeaWorld)
        {
            CORE_UI_NODE *coreDataNode;
            CORE_UI_NODE *coordinatorNode;
            iface->Send_Message(3020, iface->FindEntityByName(g_navigatorWindowName, 0), 0, 0);
            m_loadedSeaWorld = 0;
            for (playerIdx = 0; playerIdx < g_coreTable.count; ++playerIdx)
            {
                if (!g_coreTable.chars[playerIdx].player)
                    continue;
                eventId = (int)iface->Send_Message(2001, iface->GetSelectedEntityId(), 0, g_argTypeAddCoreCharacter,
                                                   g_coreTable.chars[playerIdx].player);
                g_coreTable.chars[playerIdx].player->SetNodeHandle(eventId);
                uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                if (!uiNode)
                    continue;
                uiNode->player = g_coreTable.chars[playerIdx].player;
                uiNode->player->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
                g_coreTable.chars[playerIdx].player->m_pMarqueStates = &g_marqueStates[0];
                g_coreTable.chars[playerIdx].player->m_pWorldTable = &g_worldTable.count;
                iface->Send_Message(704, iface->GetSelectedEntityId(), 0, g_coreCharacterDataArgTypes,
                                    g_coreTable.chars[playerIdx].player->GetNodeHandle(), 12, zeroArgBlock, 12,
                                    zeroArgBlock);
                iface->Send_Message(14, eventId, 0, g_argTypeCoreCharacterData, 0);
                coreDataNode = uiNode;
                memcpy(coreDataNode->data, g_coreTable.chars[playerIdx].data,
                       sizeof(g_coreTable.chars[playerIdx].data));
                coreDataNode->fieldValues[0] = coreDataNode->data[9];
                coreDataNode->fieldValues[1] = coreDataNode->data[10];
                coreDataNode->fieldValues[2] = coreDataNode->data[11];
                coreDataNode->fieldValues[3] = coreDataNode->data[12];
                coreDataNode->fieldValues[4] = coreDataNode->data[13];
                coreDataNode->fieldValues[5] = coreDataNode->data[14];
            }
            for (playerIdx = 0; playerIdx < g_coreTable.count; ++playerIdx)
            {
                if (g_coreTable.chars[playerIdx].player)
                {
                    iface->Send_Message(3026, g_coreTable.chars[playerIdx].player->GetNodeHandle(), 0, 0);
                }
            }
            iface->Send_Message(2004, iface->GetSelectedEntityId(), m_id, g_seaWorldFinalizeArgType, 12, zeroArgBlock);
            iface->SetCameraVectors(0, &g_coreTable.world.fieldValues[0], &g_coreTable.world.fieldValues[3]);
            worldInfo = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldInfo)
            {
                worldNode = (CORE_UI_NODE *)iface->GetEntity(worldInfo->nodeHandle);
                if (worldNode)
                {
                    worldNode->fieldValues[0] = g_coreTable.world.fieldValues[0];
                    worldNode->fieldValues[1] = g_coreTable.world.fieldValues[1];
                    worldNode->fieldValues[2] = g_coreTable.world.fieldValues[2];
                    worldNode->fieldValues[3] = g_coreTable.world.fieldValues[3];
                    worldNode->fieldValues[4] = g_coreTable.world.fieldValues[4];
                    worldNode->fieldValues[5] = g_coreTable.world.fieldValues[5];
                }
            }
            if (g_coreTable.hasCoordData)
            {
                coordinatorNode = (CORE_UI_NODE *)iface->GetEntity(iface->FindEntityByName(g_coordinatorWindowName, 0));
                if (coordinatorNode)
                {
                    memcpy(((COORDINATOR *)coordinatorNode)->GetData(), g_coreTable.coordData,
                           sizeof(g_coreTable.coordData));
                    iface->Send_Message(3026, coordinatorNode->id, 0, 0);
                }
            }
            iface->Send_Message(3026, iface->FindEntityByName(g_planeWindowName, 0), 0, 0);
            return 1;
        }
        if (m_loadedLandWorld)
        {
            CORE_NODE_POINTER branchTemp;
            m_loadedLandWorld = 0;
            for (playerIdx = 0; playerIdx < g_townRecordCount; ++playerIdx)
            {
                if (!g_townRecords[playerIdx].active)
                    continue;
                eventId = (int)iface->Send_Message(2001, iface->GetSelectedEntityId(), 0, g_argTypeAddTown,
                                                   g_townRecords[playerIdx].player);
                g_townRecords[playerIdx].player->SetNodeHandle(eventId);
                uiNode = (CORE_UI_NODE *)iface->GetEntity(eventId);
                if (!uiNode)
                    continue;
                uiNode->player = g_townRecords[playerIdx].player;
                iface->Send_Message(704, iface->GetSelectedEntityId(), 0, g_townDataArgTypes,
                                    uiNode->player->GetNodeHandle(), 12, zeroArgBlock, 12, zeroArgBlock);
                iface->Send_Message(14, eventId, 0, g_argTypeTownData, 0);
                branchTemp.node = uiNode;
                memcpy(branchTemp.node->data, g_townRecords[playerIdx].data, sizeof(g_townRecords[playerIdx].data));
                iface->Send_Message(3026, eventId, 0, 0);
            }
            iface->Send_Message(2004, iface->GetSelectedEntityId(), m_id, g_landWorldFinalizeArgType, 12, zeroArgBlock);
            iface->SetCameraVectors(0, &g_townWorldBlock.fieldValues[0], &g_townWorldBlock.fieldValues[3]);
            worldInfo = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldInfo)
            {
                worldNode = (CORE_UI_NODE *)iface->GetEntity(worldInfo->nodeHandle);
                if (worldNode)
                {
                    worldNode->fieldValues[0] = g_townWorldBlock.fieldValues[0];
                    worldNode->fieldValues[1] = g_townWorldBlock.fieldValues[1];
                    worldNode->fieldValues[2] = g_townWorldBlock.fieldValues[2];
                    worldNode->fieldValues[3] = g_townWorldBlock.fieldValues[3];
                    worldNode->fieldValues[4] = g_townWorldBlock.fieldValues[4];
                    worldNode->fieldValues[5] = g_townWorldBlock.fieldValues[5];
                }
            }
            return 1;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// 0x10008C00: OpenDialogTerminal.
// ---------------------------------------------------------------------------

// The reference schedules the vtable load for the message send before the
// inline strlen scan and the filename argument push after the scan address
// setup; VC6 /Ow reproduces that scheduling for this function.
#pragma optimize("w", on)

int LCORE::OpenDialogTerminal(PLAYER *player)
{
    VAPI *iface = m_slots[m_mode].iface;
    if (m_selectedPlayer < 0)
        return 0;
    int idx = -1;
    for (int i = 0; i < m_playerCount; ++i)
    {
        if (player == m_players[i])
        {
            idx = i;
            break;
        }
    }
    if (idx < 0)
        return 0;
    if (iface->FindEntityByName(g_dialogTerminalOpenCheckName, 0) > 0)
        return 0;
    m_dialogWindow = iface->CreateEntityDefault(g_dialogTerminalWindowTitle, 512, 0);
    VAPI_SEND_MESSAGE_OF(iface)(iface, 32, 0, 0, 0);
    wsprintfA(NewFileName, g_dialogCharacterPathFormat, m_players[idx]->m_profile.m_name,
              m_players[idx]->m_profile.m_dialog);
    NewFileName[strlen(NewFileName) - 2] = 0;
    if (VAPI_SEND_MESSAGE_OF(iface)(iface, 8, m_dialogWindow, m_id, g_dialogDataArgType, strlen(NewFileName) + 1,
                                    NewFileName))
    {
        if (m_dialogWindow > 0)
            VAPI_SEND_COMMAND_OF(iface)(iface, 12, 0, m_dialogWindow, 0);
        m_dialogWindow = -1;
        return 0;
    }
    VAPI_SEND_MESSAGE_OF(iface)(iface, 6, m_dialogWindow, m_id, g_argTypeDialogTerminal, 0);
    m_api->SetupCursor(1, 0);
    m_audio->PlaySoundByName(m_players[idx]->m_profile.m_name, 0, 0);
    return 1;
}

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// 0x10008DC0: LoadQuest.
// ---------------------------------------------------------------------------

int LCORE::LoadQuest(const char *name, int loadAction)
{
    if (m_scriptCount >= 256)
        return 0;
    CORE_SCRIPT *newScript = new CORE_SCRIPT;
    CORE_SCRIPT *script = newScript ? newScript : 0;
    m_scripts[m_scriptCount] = script;
    if (!m_scripts[m_scriptCount])
        return 0;
    m_scripts[m_scriptCount]->SetBasePath(g_questDirectory);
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

// ---------------------------------------------------------------------------
// 0x10008F00: AdvanceStoryLine.
// ---------------------------------------------------------------------------

// The reference keeps the record pointer in a register across the clamp's
// field store and schedules the stored value before the local update; VC6 /Ow
// reproduces both for this function.
#pragma optimize("w", on)
int LCORE::AdvanceStoryLine(long sl_index)
{
    try
    {
        if (sl_index < 0 || sl_index >= m_scriptCount)
            return 0;
        if (!m_scripts[sl_index]->m_isOpen)
            return 0;
        CORE_Trace(this, g_checkOkTrace);
        int cur = m_scripts[sl_index]->GetCurrentRecord();
        char name[260];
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
            CORE_Trace(this, g_storyAdvancedFormat, m_scripts[sl_index]->m_fileName, m_scripts[sl_index]->m_recName);
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

#pragma optimize("", on)

// ---------------------------------------------------------------------------
// 0x100090F0: SetStoryLineQuest.
// ---------------------------------------------------------------------------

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
        wsprintfA(fileName, g_storyFileNameFormat, story_name);
        index = FindScriptByName(this, fileName);
        if (index < 0)
            return 0;
        m_scripts[index]->LoadRecordByName(quest_name);
        int cur = m_scripts[index]->GetCurrentRecord();
        if (cur >= (int)m_scripts[index]->m_recordCount)
        {
            CORE_Trace(this, g_storyClosedFormat, m_scripts[index]->m_fileName);
            return 1;
        }
        g_action.LoadAction(m_slots[0].iface, m_scripts[index]->m_recCommand);
        CORE_Trace(this, g_setStoryQuestFormat, m_scripts[index]->m_recName, m_scripts[index]->m_fileName);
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
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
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

// ---------------------------------------------------------------------------
// 0x100092D0: CheckQuests.
// ---------------------------------------------------------------------------

void LCORE::CheckQuests()
{
    char dataBuffer[72];
    char name[256];
    IDF idf;
    CORE_Trace(this, g_questsCheckingTrace);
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
            unsigned char sub;
            unsigned char type = *cursor++;
            if (type != cmd)
                continue;
            CORE_Trace(this, g_storyLineQuestTrace, script->m_fileName, script->m_recName);
            sub = *cursor++;
            if (type == 1)
            {
                switch (sub)
                {
                    case 12:
                    {
                        CORE_Trace(this, g_traceObtainRank);
                        dword value;
                        memcpy(&value, cursor, sizeof(value));
                        cursor += sizeof(value);
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.m_rankNum >= (int)value)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 0:
                    {
                        CORE_Trace(this, g_traceObtainPerson);
                        cursor += sizeof(dword);
                        dword len = *(const dword *)(cursor - sizeof(dword));
                        memcpy(name, cursor, len);
                        int count = m_playerCount;
                        PLAYER **players = m_players;
                        int idx = -1;
                        for (int j = 0; j < count; ++j)
                        {
                            if (!strcmp(players[j]->m_profile.m_name, name))
                            {
                                idx = j;
                                break;
                            }
                        }
                        if (idx >= 0 && idx != m_selectedPlayer
                            && m_players[m_selectedPlayer]->FindChild(m_players[idx]) >= 0)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 24:
                    {
                        CORE_Trace(this, g_traceObtainOfficer);
                        int slot;
                        memcpy(&slot, cursor, sizeof(slot));
                        cursor += sizeof(slot);
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (slot >= 0 && slot < 6 && cur->m_slots[slot])
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 20:
                    {
                        CORE_Trace(this, g_traceObtainReputation);
                        dword value;
                        memcpy(&value, cursor, sizeof(value));
                        cursor += sizeof(value);
                        PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.m_reputation >= (int)value)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 3:
                    {
                        CORE_Trace(this, g_traceObtainItem);
                        dword len;
                        memcpy(&len, cursor, sizeof(len));
                        cursor += sizeof(len);
                        memcpy(name, cursor, len);
                        cursor += len;
                        PLAYER *cur = m_players[m_selectedPlayer];
                        int need;
                        memcpy(&need, cursor, sizeof(need));
                        cursor += sizeof(need);
                        int have = cur->GetItem(name);
                        if (have >= need && have)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 4:
                    {
                        CORE_Trace(this, g_traceObtainGoods);
                        dword len;
                        memcpy(&len, cursor, sizeof(len));
                        cursor += sizeof(len);
                        memcpy(name, cursor, len);
                        cursor += len;
                        PLAYER *cur = m_players[m_selectedPlayer];
                        int need;
                        memcpy(&need, cursor, sizeof(need));
                        cursor += sizeof(need);
                        int have = cur->GetGoods(name);
                        if (have >= need && have)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    default:
                        break;
                }
            }
            else if (type == 2)
            {
                if (!sub)
                {
                    CORE_Trace(this, g_traceKillPerson);
                    cursor += sizeof(dword);
                    dword len = *(const dword *)(cursor - sizeof(dword));
                    memcpy(name, cursor, len);
                    int count = m_playerCount;
                    PLAYER **players = m_players;
                    int idx = -1;
                    for (int j = 0; j < count; ++j)
                    {
                        if (!strcmp(players[j]->m_profile.m_name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0 && idx != m_selectedPlayer)
                    {
                        PLAYER *p = m_players[idx];
                        if (!((p->m_state & 1) && (p->m_state & 2)))
                            AdvanceStoryLine(scriptIdx);
                    }
                }
            }
            else if (type == 3)
            {
                if (!sub)
                {
                    CORE_Trace(this, g_traceEscortPerson);
                    dword len;
                    memcpy(&len, cursor, sizeof(len));
                    cursor += sizeof(len);
                    memcpy(name, cursor, len);
                    cursor += len;
                    int idx = -1;
                    for (int j = 0; j < m_playerCount; ++j)
                    {
                        if (!strcmp(m_players[j]->m_profile.m_name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0)
                    {
                        cursor++;
                        if (cursor[-1] == 7)
                        {
                            cursor += sizeof(dword);
                            memcpy(dataBuffer, cursor, sizeof(dataBuffer));
                            PLAYER *p = m_players[idx];
                            if (!strcmp(p->m_profile.m_location.m_name, dataBuffer)
                                && p->m_profile.m_location.m_type != 1)
                                AdvanceStoryLine(scriptIdx);
                        }
                    }
                }
            }
            else if (type == 4 && sub == 18)
            {
                CORE_Trace(this, g_traceMatch);
                dword len;
                memcpy(&len, cursor, sizeof(len));
                cursor += sizeof(len);
                memcpy(name, cursor, len);
                cursor += len;
                idf.Open(g_nationsIdfPathQuest);
                int found = idf.FindRecord(g_idfNameFieldQuest, name);
                idf.Close();
                if (found < 0)
                    found = 0;
                unsigned char tag = *cursor++;
                if (tag)
                {
                    if (tag == 7)
                    {
                        memcpy(dataBuffer, cursor + sizeof(dword), sizeof(dataBuffer));
                        for (int nationIdx = 0; nationIdx < (int)g_worldTable.count; ++nationIdx)
                        {
                            if (!strcmp(dataBuffer, dataBuffer))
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
                    memcpy(&len, cursor, sizeof(len));
                    cursor += sizeof(len);
                    memcpy(name, cursor, len);
                    int idx = -1;
                    for (int j = 0; j < m_playerCount; ++j)
                    {
                        if (!strcmp(m_players[j]->m_profile.m_name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0 && m_players[idx]->m_profile.m_nation == found)
                        AdvanceStoryLine(scriptIdx);
                }
            }
        }
    }
}

// 0x10009A30: HandlePlayerDeath (player death / event handling).
// ---------------------------------------------------------------------------

void LCORE::HandlePlayerDeath(CORE_PACKET *packet)
{
    m_questCheckPending = 1;
    if (!packet)
        return;
    PLAYER *p = 0;
    CORE_PACKET_FIELD *fields = (CORE_PACKET_FIELD *)&packet->argument;
    dword argument = fields[0].value;
    ++fields;
    switch (argument)
    {
        case 2011:
            p = fields[0].player;
            if (p->m_profile.m_isPlayer == 1)
            {
                if (GetTickCount() & 1)
                {
                    m_questCheckPending = 1;
                    m_state = 1;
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
                    m_state = 1;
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
                    VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(
                        m_slots[0].iface, 19, m_slots[0].iface->FindEntityByName(g_cameraFollowWindowNameAlt, 0), 0, 0);
                }
                m_sequenceTimer = 10000;
                return;
            }
            else
            {
                if ((p->m_profile.m_flags & 1) || m_selectedPlayer < 0)
                {
                }
                else
                {
                    m_players[m_selectedPlayer]->RemoveChild(p);
                }
            }
            break;
        case 2018:
            p = fields[0].player;
            if (p && p->m_profile.m_isPlayer == 1)
            {
                if (GetTickCount() & 1)
                {
                    m_questCheckPending = 1;
                    m_state = 1;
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
                    m_state = 1;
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
                    VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(
                        m_slots[0].iface, 19, m_slots[0].iface->FindEntityByName(g_cameraFollowWindowName, 0), 0, 0);
                }
                m_sequenceTimer = 0;
                return;
            }
            else if (p)
            {
                if ((p->m_profile.m_flags & 1) || m_selectedPlayer < 0)
                {
                }
                else
                {
                    m_players[m_selectedPlayer]->RemoveChild(p);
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

// ---------------------------------------------------------------------------
// 0x1000CB40: CheckMarques.
// ---------------------------------------------------------------------------

void LCORE::CheckMarques()
{
    if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
    {
        if (m_players[m_selectedPlayer]->GetItem(g_englishLetterOfMarque) > 0 && g_marqueStates[0] != 1)
            m_players[m_selectedPlayer]->TakeItem(g_englishLetterOfMarqueTake, 1);
        if (m_players[m_selectedPlayer]->GetItem(g_spanishLetterOfMarque) > 0 && g_marqueStates[3] != 1)
            m_players[m_selectedPlayer]->TakeItem(g_spanishLetterOfMarqueTake, 1);
        if (m_players[m_selectedPlayer]->GetItem(g_frenchLetterOfMarque) > 0 && g_marqueStates[2] != 1)
            m_players[m_selectedPlayer]->TakeItem(g_frenchLetterOfMarqueTake, 1);
    }
}
