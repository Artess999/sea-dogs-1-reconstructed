#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

struct CORE_INTERFACE_DESC
{
    dword type;          // +0x00
    dword unk_04[3];     // +0x04
    float scale;         // +0x10
    dword unk_14[7];     // +0x14
    int rect[4];         // +0x30
    dword unk_40[9];     // +0x40
    CORE_UI_NODE *node;  // +0x64
    dword unk_68[2];     // +0x68
    int screen[2];       // +0x70
};

static int CoreStrLen(const char *text)
{
    return (int)strlen(text);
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
            m_audio->ControlSound(0xFFFFFFFF, 0);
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
            m_renderer->DrawSpriteBlend(0, m_screenTexture, -2, (RECT *)fullRect, (RECT *)fullRect, 0);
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
        {
            int tex = m_renderer->LoadSprite(g_loadingScreenPath);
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
        iface = m_slots[m_mode].iface;
        strcpy(m_slots[m_mode].name, logic_name);
        int newScreen[2];
        m_api->GetScreenSize(newScreen);
        m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_NONE);
        CORE_INTERFACE_DESC desc;
        desc.screen[0] = 0;
        desc.screen[1] = 0;
        desc.screen[0] = newScreen[0];
        desc.screen[1] = newScreen[1];
        desc.type = 9;
        desc.rect[0] = 0;
        desc.rect[1] = 0;
        desc.rect[2] = newScreen[0];
        desc.rect[3] = newScreen[1];
        desc.scale = 1.2f;
        int windowId = iface->AddCamera(&desc);
        m_slots[m_mode].window = iface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        iface->SetControlledEntity(m_slots[m_mode].window);
        desc.node = (CORE_UI_NODE *)iface->GetEntity(m_slots[m_mode].window);
        if (desc.node && m_selectedPlayer >= 0)
            desc.node->player = m_players[m_selectedPlayer];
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
        CORE_ENV *env;
        if (m_selectedPlayer >= 0)
        {
            m_players[m_selectedPlayer]->m_stateFlags = 0;
            env = (CORE_ENV *)m_api->GetGameConfig();
            if (env)
                m_players[m_selectedPlayer]->m_block.flags = env->flags;
        }
        m_previousMode = m_mode;
        ENGINE_CONFIG view;
        view.changeFlags = 16;
        view.clearScreen = 0;
        m_api->ChangeMode(&view, 0);
        m_audio->ControlSound(0xFFFFFFFF, 0);
        if (m_musicPending)
        {
            m_audio->PlaySoundByName(m_musicName, 0, 0);
            m_musicPending = 0;
        }
        if (m_screenTexture >= 0)
        {
            m_renderer->ReleaseSprite(m_screenTexture);
            m_screenTexture = -1;
        }
        m_mode = 0;
        m_api->SetupCursor(3, 0);
        VAPI *iface = m_slots[m_mode].iface;
        env = (CORE_ENV *)m_api->GetGameConfig();
        if (env->unk_000[20] & 1)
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
        iface = m_slots[m_mode].iface;
        int shader = iface->CreateEntityDefault(g_shaderWidgetType, 512, 0);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 13, shader, 0, g_shaderEventArgTypes, 1, 1, 2000);
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        strcpy(m_slots[m_mode].name, logic_name);
        m_slots[m_mode].window = iface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        iface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(m_slots[m_mode].window);
        if (node && m_selectedPlayer >= 0)
            node->player = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(iface)(iface, 14, iface->GetSelectedEntityId(), 0, 0);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 2009, m_slots[m_mode].window, 0, g_prevLocationArgType, 72, &m_prevLocation);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 3000, m_slots[m_mode].window, 0, g_locationArgType, 72, &m_location);
        if (m_interfaceDataSize > 0)
            VAPI_SEND_MESSAGE_OF(iface)(iface, 516, m_slots[m_mode].window, 0, g_interfaceDataArgType,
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
        VAPI_SEND_MESSAGE_OF(iface)(iface, 23, iface->GetSelectedEntityId(), 0, g_argTypeMainReady, 1);
        m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
        m_api->SetFrameFlags(4);
        g_action.SetInterface(m_slots[0].iface, 5000);
        char locationText[260];
        GetLocationText(&m_location, locationText);
        wsprintfA(NewFileName, g_locationTextFormat, locationText);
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
        m_audio->ControlSound(0xFFFFFFFF, 0);
        m_audio->ControlMusic(0);
        if (m_musicPending)
        {
            m_audio->PlaySoundByName(m_musicName, 0, 0);
            m_musicPending = 0;
        }
        m_mode = 2;
        m_api->SetupCursor(2, 0);
        VAPI *iface = m_slots[m_mode].iface;
        CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
        if (env->unk_000[20] & 1)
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
                rc = src;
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
        iface = m_slots[m_mode].iface;
        strcpy(m_slots[m_mode].name, logic_name);
        int shader = iface->CreateEntityDefault(g_sublevelShaderWidgetType, 512, 0);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 13, shader, 0, g_sublevelShaderEventArgTypes, 1, 1, 5000);
        m_slots[m_mode].window = iface->CreateEntityDefault(m_slots[m_mode].name, 0, 0);
        iface->SetControlledEntity(m_slots[m_mode].window);
        CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(m_slots[m_mode].window);
        if (node && m_selectedPlayer >= 0)
            node->player = m_players[m_selectedPlayer];
        VAPI_SEND_MESSAGE_OF(iface)(iface, 14, iface->GetSelectedEntityId(), 0, 0);
        iface = m_slots[m_mode].iface;
        int nodeHandle = (int)VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0,
                                                          g_argTypeSublevelNode, sub_PTR);
        node = (CORE_UI_NODE *)iface->GetEntity(nodeHandle);
        if (node)
            node->player = m_players[m_selectedPlayer];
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

int LCORE::LoadCharacters()
{
    try
    {
        int zeroArgBlock[3];
        memset(zeroArgBlock, 0, sizeof(zeroArgBlock));
        CheckMarques();
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        VAPI *iface = m_slots[m_mode].iface;
        for (int i = 0; i < m_playerCount; ++i)
        {
            CORE_PLAYER *p = m_players[i];
            if (p)
            {
                p->m_ship.goods[0] = 0;
                p->m_ship.goods[1] = 0;
                p->m_ship.goods[2] = 0;
            }
        }
        if (!m_loadedLandWorld)
        {
            if (!m_loadedSeaWorld)
            {
                int playerIndex = 0;
                while (playerIndex < m_playerCount)
                {
                    CORE_PLAYER *p = m_players[playerIndex];
                    if (p->m_profile.flags & 1)
                    {
                        p->m_state = 3;
                        p->m_ship.hullCur = p->m_ship.hullMax;
                        p->m_ship.hullRatio = 1.0f;
                        p->m_ship.crewCur = p->m_ship.crewMax;
                        p->m_ship.crewRatio = 1.0f;
                    }
                    int st = p->m_state;
                    if ((st & 1) == 0 || (st & 2) == 0)
                    {
                        p->m_state = 0;
                        ++playerIndex;
                        continue;
                    }
                    if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer]->FindChildSlot(p) >= 0)
                    {
                        ++playerIndex;
                        continue;
                    }
                    if (playerIndex < 0 || playerIndex >= m_playerCount)
                    {
                        ++playerIndex;
                        continue;
                    }
                    CORE_PLAYER *cur = m_players[playerIndex];
                    int locType = cur->m_profile.location.type;
                    if (!locType || m_location.type != locType
                        || _strcmpi(m_location.name, cur->m_profile.location.name))
                    {
                        ++playerIndex;
                        continue;
                    }
                    int ev = (int)VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0,
                                                              g_argTypeAddCharacter, m_players[playerIndex]);
                    cur->m_profile.nodeHandle = ev;
                    CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(ev);
                    if (!node)
                    {
                        ++playerIndex;
                        continue;
                    }
                    node->player = m_players[playerIndex];
                    VAPI_SEND_MESSAGE_OF(iface)(iface, 704, iface->GetSelectedEntityId(), 0, g_characterDataArgTypes,
                                                cur->m_profile.nodeHandle, 12, zeroArgBlock, 12, zeroArgBlock);
                    ++playerIndex;
                }
                VAPI_SEND_MESSAGE_OF(iface)(iface, 2004, iface->GetSelectedEntityId(), m_id, g_seaWorldDataArgType, 12,
                                            zeroArgBlock);
                return 1;
            }
        }
        else if (!m_loadedSeaWorld)
        {
            m_loadedLandWorld = 0;
            for (int ti = 0; ti < g_townRecordCount; ++ti)
            {
                CORE_TOWN_RECORD *rec = &g_townRecords[ti];
                if (!rec->active)
                    continue;
                CORE_PLAYER *p = rec->player;
                if (!p)
                    continue;
                int ev =
                    (int)VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0, g_argTypeAddTown, p);
                p->m_profile.nodeHandle = ev;
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(ev);
                if (!node)
                    continue;
                node->player = p;
                VAPI_SEND_MESSAGE_OF(iface)(iface, 704, iface->GetSelectedEntityId(), 0, g_townDataArgTypes,
                                            p->m_profile.nodeHandle, 12, zeroArgBlock, 12, zeroArgBlock);
                VAPI_SEND_MESSAGE_OF(iface)(iface, 14, ev, 0, g_argTypeTownData, 0);
                for (int tk = 0; tk < 4; ++tk)
                    node->data[tk] = rec->data[tk];
                VAPI_SEND_MESSAGE_OF(iface)(iface, 3026, ev, 0, 0);
            }
            VAPI_SEND_MESSAGE_OF(iface)(iface, 2004, iface->GetSelectedEntityId(), m_id, g_landWorldFinalizeArgType, 12,
                                        zeroArgBlock);
            iface->SetCameraVectors(0, &g_townWorldBlock.fieldValues[0], &g_townWorldBlock.fieldValues[3]);
            CORE_WORLD_STATE *ws = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (ws)
            {
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(ws->nodeHandle);
                if (node)
                {
                    for (int k = 0; k < 6; ++k)
                        node->fieldValues[k] = g_townWorldBlock.fieldValues[k];
                }
            }
            return 1;
        }
        int nav = iface->FindEntityByName(g_navigatorWindowName, 0);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 3020, nav, 0, 0);
        m_loadedSeaWorld = 0;
        for (int ci = 0; ci < g_coreTable.count; ++ci)
        {
            CORE_CHAR_RECORD *rec = &g_coreTable.chars[ci];
            if (!rec->player)
                continue;
            CORE_PLAYER *p = rec->player;
            int ev = (int)VAPI_SEND_MESSAGE_OF(iface)(iface, 2001, iface->GetSelectedEntityId(), 0,
                                                      g_argTypeAddCoreCharacter, p);
            p->m_profile.nodeHandle = ev;
            CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(ev);
            if (!node)
                continue;
            node->player = p;
            p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
            p->m_pMarqueStates = &g_marqueStates[0];
            p->m_pWorldTable = &g_worldTable.count;
            VAPI_SEND_MESSAGE_OF(iface)(iface, 704, iface->GetSelectedEntityId(), 0, g_coreCharacterDataArgTypes,
                                        p->m_profile.nodeHandle, 12, zeroArgBlock, 12, zeroArgBlock);
            VAPI_SEND_MESSAGE_OF(iface)(iface, 14, ev, 0, g_argTypeCoreCharacterData, 0);
            memcpy(node->data, rec->data, sizeof(rec->data));
            for (int k = 0; k < 6; ++k)
                node->fieldValues[k] = node->data[9 + k];
        }
        for (int j = 0; j < g_coreTable.count; ++j)
        {
            CORE_PLAYER *p = g_coreTable.chars[j].player;
            if (p)
                VAPI_SEND_MESSAGE_OF(iface)(iface, 3026, p->m_profile.nodeHandle, 0, 0);
        }
        VAPI_SEND_MESSAGE_OF(iface)(iface, 2004, iface->GetSelectedEntityId(), m_id, g_seaWorldFinalizeArgType, 12,
                                    zeroArgBlock);
        iface->SetCameraVectors(0, &g_coreTable.world.fieldValues[0], &g_coreTable.world.fieldValues[3]);
        CORE_WORLD_STATE *ws = (CORE_WORLD_STATE *)iface->GetCamera(0);
        if (ws)
        {
            CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(ws->nodeHandle);
            if (node)
            {
                for (int k = 0; k < 6; ++k)
                    node->fieldValues[k] = g_coreTable.world.fieldValues[k];
            }
        }
        if (g_coreTable.hasCoordData)
        {
            int h = iface->FindEntityByName(g_coordinatorWindowName, 0);
            CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(h);
            if (node)
            {
                dword *coordData = ((COORDINATOR_API *)node)->GetData();
                memcpy(coordData, g_coreTable.coordData, sizeof(g_coreTable.coordData));
                VAPI_SEND_MESSAGE_OF(iface)(iface, 3026, node->id, 0, 0);
            }
        }
        int plane = iface->FindEntityByName(g_planeWindowName, 0);
        VAPI_SEND_MESSAGE_OF(iface)(iface, 3026, plane, 0, 0);
        return 1;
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
}

// 0x10008C00: OpenDialogTerminal.
// ---------------------------------------------------------------------------

int LCORE::OpenDialogTerminal(CORE_PLAYER *player)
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
    wsprintfA(NewFileName, g_dialogCharacterPathFormat, m_players[idx]->m_profile.name,
              m_players[idx]->m_profile.dialog);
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
    m_audio->PlaySoundByName(m_players[idx]->m_profile.name, 0, 0);
    return 1;
}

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
    if (m_scripts[m_scriptCount]->Open(name))
    {
        m_scripts[m_scriptCount]->LoadRecord(0);
        int newCount = m_scriptCount + 1;
        m_scriptCount = newCount;
        if (loadAction)
        {
            if (newCount > 0)
            {
                for (int i = 0; i < m_scriptCount; ++i)
                {
                    if (!_strcmpi(m_scripts[i]->m_fileName, name))
                    {
                        g_action.LoadAction(m_slots[0].iface, m_scripts[i]->m_recCommand);
                        return 1;
                    }
                }
            }
        }
        return 1;
    }
    CORE_SCRIPT *failedScript = m_scripts[m_scriptCount];
    if (failedScript)
    {
        failedScript->FreeBuffer();
        delete failedScript;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x10008F00: AdvanceStoryLine.
// ---------------------------------------------------------------------------

int LCORE::AdvanceStoryLine(long sl_index)
{
    try
    {
        if (sl_index < 0)
            return 0;
        if (sl_index >= m_scriptCount)
            return 0;
        if (!m_scripts[sl_index]->m_isOpen)
            return 0;
        CORE_Trace(this, g_checkOkTrace);
        int cur = m_scripts[sl_index]->GetCurrentRecord();
        char name[256];
        name[0] = 0;
        if (cur < (int)m_scripts[sl_index]->m_recordCount)
            strcpy(name, m_scripts[sl_index]->m_recNext);
        int next = cur + 1;
        if (next < (int)m_scripts[sl_index]->m_recordCount)
        {
            m_scripts[sl_index]->LoadRecord(next);
            g_action.LoadAction(m_slots[0].iface, name);
            g_action.LoadAction(m_slots[0].iface, m_scripts[sl_index]->m_recCommand);
            m_questAdvanced = 1;
            CORE_Trace(this, g_storyAdvancedFormat, m_scripts[sl_index]->m_fileName, m_scripts[sl_index]->m_recName);
        }
        else
        {
            m_scripts[sl_index]->m_currentRecord = (int)m_scripts[sl_index]->m_recordCount - 1;
            m_scripts[sl_index]->LoadRecord((int)m_scripts[sl_index]->m_recordCount - 1);
            g_action.LoadAction(m_slots[0].iface, name);
        }
        return 1;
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
}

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
    CORE_IDF idf;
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
                        CORE_PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.rankNum >= (int)value)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 0:
                    {
                        CORE_Trace(this, g_traceObtainPerson);
                        dword len;
                        memcpy(&len, cursor, sizeof(len));
                        cursor += sizeof(len);
                        memcpy(name, cursor, len);
                        cursor += len;
                        int count = m_playerCount;
                        CORE_PLAYER **players = m_players;
                        int idx = -1;
                        for (int j = 0; j < count; ++j)
                        {
                            if (!strcmp(players[j]->m_profile.name, name))
                            {
                                idx = j;
                                break;
                            }
                        }
                        if (idx >= 0 && idx != m_selectedPlayer
                            && players[m_selectedPlayer]->FindChild(players[idx]) >= 0)
                            AdvanceStoryLine(scriptIdx);
                        break;
                    }
                    case 24:
                    {
                        CORE_Trace(this, g_traceObtainOfficer);
                        int slot;
                        memcpy(&slot, cursor, sizeof(slot));
                        cursor += sizeof(slot);
                        CORE_PLAYER *cur = m_players[m_selectedPlayer];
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
                        CORE_PLAYER *cur = m_players[m_selectedPlayer];
                        if (cur->m_profile.reputation >= (int)value)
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
                        CORE_PLAYER *cur = m_players[m_selectedPlayer];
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
                        CORE_PLAYER *cur = m_players[m_selectedPlayer];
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
                    dword len;
                    memcpy(&len, cursor, sizeof(len));
                    cursor += sizeof(len);
                    memcpy(name, cursor, len);
                    cursor += len;
                    int count = m_playerCount;
                    CORE_PLAYER **players = m_players;
                    int idx = -1;
                    for (int j = 0; j < count; ++j)
                    {
                        if (!strcmp(players[j]->m_profile.name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0 && idx != m_selectedPlayer)
                    {
                        CORE_PLAYER *p = players[idx];
                        int st = p->m_state;
                        if (!((st & 1) && (st & 2)))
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
                        if (!strcmp(m_players[j]->m_profile.name, name))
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
                            CORE_PLAYER *p = m_players[idx];
                            if (!strcmp(p->m_profile.location.name, dataBuffer) && p->m_profile.location.type != 1)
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
                        if (!strcmp(m_players[j]->m_profile.name, name))
                        {
                            idx = j;
                            break;
                        }
                    }
                    if (idx >= 0 && m_players[idx]->m_profile.nation == found)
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
    CORE_PLAYER *p = 0;
    switch (packet->argument)
    {
        case 2011:
            p = packet->player;
            if (p->m_profile.isPlayer == 1)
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
                            unk_988 = 0;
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
                                unk_988 = 0;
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
                                unk_988 = 0;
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
                if ((p->m_profile.flags & 1) || m_selectedPlayer < 0)
                {
                }
                else
                {
                    m_players[m_selectedPlayer]->RemoveChild(p);
                }
            }
            break;
        case 2018:
            p = packet->player;
            if (p && p->m_profile.isPlayer == 1)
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
                            unk_988 = 0;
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
                                unk_988 = 0;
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
                                unk_988 = 0;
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
                if ((p->m_profile.flags & 1) || m_selectedPlayer < 0)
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
    int result = m_selectedPlayer;
    if (result >= 0 && m_players[result])
    {
        CORE_PLAYER *p = m_players[result];
        if (p->GetItem(g_englishLetterOfMarque) > 0 && g_marqueStates[0] != 1)
            p->TakeItem(g_englishLetterOfMarqueTake, 1);
        if (p->GetItem(g_spanishLetterOfMarque) > 0 && g_marqueStates[3] != 1)
            p->TakeItem(g_spanishLetterOfMarqueTake, 1);
        result = p->GetItem(g_frenchLetterOfMarque);
        if (result > 0 && g_marqueStates[2] != 1)
            p->TakeItem(g_frenchLetterOfMarqueTake, 1);
    }
}
