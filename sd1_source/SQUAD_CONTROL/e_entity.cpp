#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"
#include "message_cursor.h"
#include "game_codes.h"

static const char g_traceSquadControlInit[] = "SQUAD_CONTROL::Init(void * _API)";
static const char g_traceSquadControlProcessMessageArgs[] =
    "SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
static const char g_traceSquadControlProcessMessageData[] = "SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)";
static const char g_traceSquadControlExecute[] = "SQUAD_CONTROL::Execute(DWORD DeltaTime)";
static const char g_traceSquadControlRealize[] = "SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SQUAD_CONTROL;
}

static void RollbackInit(VAPI *api, dword id, dword markerHandle)
{
    if ((long)markerHandle >= 0)
    {
        api->DeleteEntity(markerHandle);
    }
    api->SetEvent(0, id, ENGINE_EVENT_ENTITY_CREATED, 15, 4);
    api->SetEvent(0, id, ENGINE_EVENT_ENTITY_DELETED, 15, 4);
    api->SetEvent(0, id, ENGINE_EVENT_ENTITY_CREATED, 15, 8);
    api->SetEvent(0, id, ENGINE_EVENT_ENTITY_DELETED, 15, 8);
    api->SetWatcher(0, id, 1);
}

BOOL SQUAD_CONTROL::Init(void *_API)
{
    m_api = (VAPI *)_API;
    if (!m_api)
        return 0;
    g_logObject = (LOG *)m_api->GetLog();
    try
    {
        int i;
        m_dispatch = (SQC_DISPATCH *)m_api->GetCoreInterface(-1);
        if (!m_dispatch)
            return 0;
        m_hideInterface = 0;
        g_keyTable = (KEY_TABLE *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_GET_CONTROLS, 3, 0, 0));
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;
        m_flags |= 1;
        m_playerShip = (PLAYER *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_GET_PLAYER, 5, m_id, 0));
        if (!m_playerShip)
        {
            return 0;
        }
        m_currentShip = (dword)m_playerShip;
        m_rebuildList = 0;
        unk_658A0 = 0;
        unk_6682C = 0;
        m_showCommand = 1;
        m_shipCount = 0;
        m_uiMode = 1;
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 4);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 4);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 8);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 8);
        m_api->SetWatcher(1, m_id, 1);
        m_shipInfo.Init(m_api, m_renderService);
        m_shipInfo.SetSystem((PLAYER *)m_playerShip);
        m_command.Setup(m_api, m_renderService);
        m_command.SetText(g_commandText[SQUAD_COMMAND_SEA_MAP]);
        m_actionIcons[SQUAD_ACTION_FOLLOW_ME].Setup(m_api, m_renderService, "followme");
        m_actionIcons[SQUAD_ACTION_DESTROY].Setup(m_api, m_renderService, "destroy");
        m_actionIcons[SQUAD_ACTION_CAPTURE].Setup(m_api, m_renderService, "board");
        m_actionIcons[SQUAD_ACTION_RUN_AWAY].Setup(m_api, m_renderService, "runaway");
        m_commandIcons[SQUAD_COMMAND_SEA_MAP].Setup(m_api, m_renderService, "map2");
        m_commandIcons[SQUAD_COMMAND_LAND].Setup(m_api, m_renderService, "town");
        m_commandIcons[SQUAD_COMMAND_BOARDING].Setup(m_api, m_renderService, "board");
        m_commandIcons[SQUAD_COMMAND_SAIL_TO].Setup(m_api, m_renderService, "chase");
        m_commandIcons[SQUAD_COMMAND_ASSAULT].Setup(m_api, m_renderService, "assault");

        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = 64;
        rect.bottom = 50;
        OffsetRect(&rect, 5, 5);
        RECT sourceArea;
        sourceArea.left = 0;
        sourceArea.top = 0;
        sourceArea.right = 64;
        sourceArea.bottom = 50;
        RECT imageRect;
        imageRect.left = 0;
        imageRect.top = 0;
        imageRect.right = 64;
        imageRect.bottom = 64;
        m_quadTime.SetupEx(m_renderService->LoadTextureResource((dword) "icons\\time_a.tf"), rect, m_renderService,
                           imageRect, sourceArea);

        rect.left = 0;
        rect.top = 0;
        rect.right = 30;
        rect.bottom = 16;
        OffsetRect(&rect, 48, 42);
        sourceArea.left = 0;
        sourceArea.top = 0;
        sourceArea.right = 30;
        sourceArea.bottom = 16;
        imageRect.left = 0;
        imageRect.top = 0;
        imageRect.right = 32;
        imageRect.bottom = 16;

        m_commandIndex = SQUAD_COMMAND_SEA_MAP;
        m_commandIcons[SQUAD_COMMAND_SEA_MAP].SetActive(1);
        m_hasSpyglass = 0;
        m_viewMode = 0;
        PLAYER *shipPtr = m_playerShip;
        if (shipPtr)
        {
            for (i = 0; i < SQUAD_GLASS_COUNT; ++i)
            {
                if (shipPtr->GetItemCountByName(g_glassNames[i]))
                {
                    m_hasSpyglass = 1;
                    break;
                }
            }
            m_viewMode = shipPtr->m_shipSkills.m_viewMode;
        }

        m_markerHandle = m_api->CreateEntityDefault("marker", 128, 0);
        ENGINE_CONFIG *configData = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (!configData)
        {
            RollbackInit(m_api, m_id, m_markerHandle);
            m_markerHandle = 0;
            return 0;
        }

        LOCALIZED_PATH *resolver = new LOCALIZED_PATH(g_pathSuffix, g_pathPrefix, configData->language);
        if (!resolver)
        {
            RollbackInit(m_api, m_id, m_markerHandle);
            m_markerHandle = 0;
            return 0;
        }
        char infoBuf[256];

        for (i = 0; i < SQUAD_ACTION_COUNT; ++i)
        {
            g_actionText[i][0] = 0;
            resolver->ResolveKey(g_actionText[i], g_actionNames[i]);
        }
        for (i = 0; i < SQUAD_COMMAND_COUNT; ++i)
        {
            g_commandText[i][0] = 0;
            resolver->ResolveKey(g_commandText[i], g_commandNames[i]);
        }
        m_command.SetText(g_commandText[SQUAD_COMMAND_SEA_MAP]);
        resolver->ResolveKey(infoBuf, "info_bar");
        m_shipInfo.SetFormat(infoBuf);
        delete resolver;
        return 1;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlInit);
        throw;
    }
}

long SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)
{
    try
    {
        MESSAGE_PAYLOAD_CURSOR cursor;
        MESSAGE_HEAD head;
        long entityId;
        if (pMData)
        {
            cursor.SetPosition(&((MESSAGE_CURSOR *)pMData)->head.id);
            head = ((MESSAGE_CURSOR *)pMData)->head;
            cursor.SkipWords(4);
            switch (head.type)
            {
                case MSG_ENGINE_SET_DATA:
                    DELALL_sco();
                    ADDALL_sco();
                    m_selectedIndex = FindPlayerIndex();
                    return 0;
                case MSG_ENGINE_EVENT:
                    switch (head.command)
                    {
                        case ENGINE_EVENT_ENTITY_CREATED:
                            entityId = (long)cursor.PeekWord();
                            cursor.SkipWords(1);
                            entityId = (long)cursor.PeekWord();
                            cursor.SkipWords(1);
                            ADD_sco(entityId);
                            return 0;
                        case ENGINE_EVENT_ENTITY_DELETED:
                            entityId = (long)cursor.PeekWord();
                            cursor.SkipWords(1);
                            entityId = (long)cursor.PeekWord();
                            cursor.SkipWords(1);
                            DEL_sco(entityId);
                            return 0;
                    }
                    return 0;
            }
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlProcessMessageData);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlProcessMessageData);
        throw;
    }
}

long SQUAD_CONTROL::Execute(dword DeltaTime)
{
    RECT targetRect;
    RECT imageRegion;
    RECT imageSourceRegion;
    try
    {
        if (m_rebuildList)
        {
            m_rebuildList = 0;
            for (int entryNumber = 0; entryNumber < m_shipCount; ++entryNumber)
            {
                if (m_entries[entryNumber].m_ship)
                    continue;
                GAME_ENTITY *entityInfo = (GAME_ENTITY *)m_api->GetEntity(m_entries[entryNumber].m_shipId);
                if (!entityInfo)
                {
                    DEL_sco(m_entries[entryNumber].m_shipId);
                    continue;
                }
                m_entries[entryNumber].m_ship = entityInfo->m_owner;
                if (!m_entries[entryNumber].m_ship)
                {
                    m_rebuildList = 1;
                    continue;
                }
                m_entries[entryNumber].m_ship->m_profile.m_nodeHandle = m_entries[entryNumber].m_shipId;
                m_entries[entryNumber].m_data.Init(m_entries[entryNumber].m_ship, m_renderService, m_api);
                memset(&targetRect, 0, sizeof(targetRect));
                targetRect.right = 64;
                targetRect.bottom = 21;
                memset(&imageRegion, 0, sizeof(imageRegion));
                imageRegion.right = 64;
                imageRegion.bottom = 64;
                memset(&imageSourceRegion, 0, sizeof(imageSourceRegion));
                imageSourceRegion.right = 64;
                imageSourceRegion.bottom = 20;
                m_entries[entryNumber].m_icon.SetupEx(
                    m_entries[entryNumber].m_ship,
                    m_renderService->LoadTextureResource((dword) "icons\\ship_status.tf"), targetRect, m_renderService,
                    imageRegion, imageSourceRegion);

                PLAYER *ownerShip = m_playerShip;
                if (ownerShip)
                {
                    if (ownerShip == m_entries[entryNumber].m_ship)
                    {
                        m_entries[entryNumber].m_active = 1;
                        m_selectedIndex = entryNumber;
                        m_entries[entryNumber].m_data.SetSelected(1);
                        m_entries[entryNumber].m_icon.SetState(1);
                        m_entries[entryNumber].m_icon.m_healthChecks = 1;
                        if (m_selectedIndex < 0)
                        {
                            m_selectedIndex = entryNumber;
                            continue;
                        }
                    }
                    else if (ownerShip->FindSquadMember((long)m_entries[entryNumber].m_ship) < 0)
                    {
                        m_entries[entryNumber].m_active = 0;
                    }
                    else
                    {
                        m_entries[entryNumber].m_active = 1;
                        m_entries[entryNumber].m_icon.m_healthChecks = 1;
                    }
                }
            }
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlExecute);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlExecute);
        throw;
    }
    return 0;
}

long SQUAD_CONTROL::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        int eventBuf[18];
        PLAYER *ship;
        PLAYER *targetObj;
        GAME_ENTITY *entity;
        Entity *planeEntity;
        dword messagePtr;
        int playerIdx;
        dword flags;

        UpdateCommandState();
        switch (iMsg)
        {
            case WM_KEYDOWN:
                if (wParam != VK_ESCAPE)
                {
                    if (wParam == 'g')
                        m_hideInterface = (m_hideInterface == 0);
                    switch (((KEY_TABLE *)g_keyTable)->Find(0, wParam))
                    {
                        case 21:
                            m_hideInterface = 1;
                            break;
                        case 19:
                        {
                            m_viewMode++;
                            if (m_viewMode >= 3)
                                m_viewMode = 0;
                            ship = m_playerShip;
                            if (ship)
                            {
                                flags = m_viewMode << 8;
                                flags |= ship->m_shipSkills.m_viewState & 0xFFFF00FF;
                                ship->m_shipSkills.m_viewState = flags;
                            }
                            break;
                        }
                        case 14:
                            ship = m_playerShip;
                            if (ship)
                            {
                                flags = ship->m_pointers.m_stateFlags;
                                if (flags & 4)
                                {
                                    targetObj = ship->m_pointers.m_targetShip;
                                    messagePtr = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                                        m_api, MSG_PLANE_SHIP_ORDER, ship->m_profile.m_nodeHandle, 0, "ll",
                                        SHIP_ORDER_ATTACK, targetObj->m_profile.m_nodeHandle);
                                    planeEntity = (Entity *)m_api->GetEntity(m_api->FindEntityByName("plane", 0));
                                    if (planeEntity)
                                        planeEntity->ProcessMessage((LPBYTE)messagePtr);
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 2, "s",
                                                                  strlen("abordage_loader") + 1, "abordage_loader");
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, 3, 0, "ll",
                                                                  ship->m_profile.m_nodeHandle,
                                                                  targetObj->m_profile.m_nodeHandle);
                                    m_soundService->PlaySoundByName("GotoBoard", 0, 0);
                                }
                                else if ((flags & 2) && (flags & 0x40))
                                {
                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                    eventBuf[16] = PLAYER_LOCATION_TYPE_STREET;
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                                       sizeof(eventBuf), eventBuf);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0,
                                                                       0);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_MUSIC, 5, 0, "s",
                                                                       strlen("gototown") + 1, "gototown");
                                }
                                else if ((flags & 0x10) && (flags & 0x40))
                                {
                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                    eventBuf[16] = PLAYER_LOCATION_TYPE_FORT;
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                                       sizeof(eventBuf), eventBuf);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0,
                                                                       0);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_MUSIC, 5, 0, "s",
                                                                       strlen("gototown") + 1, "gototown");
                                    return 0;
                                }
                            }
                            break;
                        case 43:
                            switch (m_uiMode)
                            {
                                case 3:
                                    SelectNextShip();
                                    break;
                                case 4:
                                    CycleActionNext();
                                    break;
                                case 5:
                                    CycleCommandNext();
                                    break;
                            }
                            break;
                        case 42:
                            switch (m_uiMode)
                            {
                                case 3:
                                    SelectOtherPrev();
                                    break;
                                case 4:
                                    CycleActionPrev();
                                    break;
                                case 5:
                                    CycleCommandPrev();
                                    break;
                            }
                            break;
                        case 12:
                            switch (m_uiMode)
                            {
                                case 1:
                                    ActivateSelection();
                                    break;
                                case 3:
                                    SelectNextShip();
                                    break;
                                case 4:
                                    CycleActionNext();
                                    return 0;
                                case 5:
                                    CycleCommandNext();
                                    break;
                                default:
                                    return 0;
                            }
                            break;
                        case 13:
                            SetSquadActive(1);
                            switch (m_uiMode)
                            {
                                case 1:
                                    if (m_entries[m_selectedIndex].m_ship == m_playerShip)
                                    {
                                        m_uiMode = 5;
                                        m_command.SetText(g_commandText[m_commandIndex]);
                                    }
                                    else
                                    {
                                        m_uiMode = 4;
                                        m_command.SetText(
                                            g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
                                    }
                                    SetSquadActive(1);
                                    return 0;
                                case 5:
                                    m_uiMode = 1;
                                    SetSquadActive(0);
                                    switch (m_commandIndex)
                                    {
                                        case SQUAD_COMMAND_SEA_MAP:
                                            (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SHOW_INTERFACE, 5,
                                                                               0, "ss", strlen("map") + 1, "map",
                                                                               strlen("map") + 1, "map");
                                            (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, MSG_CORE_SET_MUSIC, 5, 0,
                                                                               "s", strlen("gotomap") + 1, "gotomap");
                                            break;
                                        case SQUAD_COMMAND_LAND:
                                        {
                                            ship = m_playerShip;
                                            if (ship)
                                            {
                                                flags = ship->m_pointers.m_stateFlags;
                                                if (flags & 2)
                                                {
                                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                                    eventBuf[16] = PLAYER_LOCATION_TYPE_STREET;
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch,
                                                                                       MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                                                       sizeof(eventBuf), eventBuf);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0, 0);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, MSG_CORE_SET_MUSIC, 5, 0, "s",
                                                        strlen("gototown") + 1, "gototown");
                                                }
                                            }
                                            break;
                                        }
                                        case SQUAD_COMMAND_BOARDING:
                                            ship = m_playerShip;
                                            if (ship)
                                            {
                                                targetObj = ship->m_pointers.m_targetShip;
                                                if (targetObj)
                                                {
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(
                                                        m_api,
                                                        MSG_ENGINE_SET_EXCLUSIVE_ENTITY,
                                                        0,
                                                        2,
                                                        "s",
                                                        strlen("abordage_loader") + 1,
                                                        "abordage_loader");
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(
                                                        m_api,
                                                        MSG_ENGINE_SET_DATA,
                                                        3,
                                                        0,
                                                        "ll",
                                                        ship->m_profile.m_nodeHandle,
                                                        targetObj->m_profile.m_nodeHandle);
                                                    m_soundService->PlaySoundByName("GotoBoard", 0, 0);
                                                }
                                            }
                                            break;
                                        case SQUAD_COMMAND_SAIL_TO:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            SetSquadActive(1);
                                            break;
                                        case SQUAD_COMMAND_ASSAULT:
                                        {
                                            m_uiMode = 1;
                                            ship = m_playerShip;
                                            if (ship)
                                            {
                                                dword stateFlags = ship->m_pointers.m_stateFlags;
                                                if (stateFlags & 0x10)
                                                {
                                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                                    eventBuf[16] = PLAYER_LOCATION_TYPE_FORT;
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch,
                                                                                       MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                                                       sizeof(eventBuf), eventBuf);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0, 0);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, MSG_CORE_SET_MUSIC, 5, 0, "s",
                                                        strlen("gototown") + 1, "gototown");
                                                }
                                            }
                                            break;
                                        }
                                        default:
                                            return 0;
                                    }
                                    break;
                                case 4:
                                    switch (m_entries[m_selectedIndex].m_data.m_actionIndex)
                                    {
                                        case SQUAD_ACTION_FOLLOW_ME:
                                        {
                                            m_uiMode = 1;
                                            SetSquadActive(0);
                                            playerIdx = FindPlayerIndex();
                                            if (playerIdx >= 0)
                                                (VAPI_SEND_MESSAGE_OF(m_api))(
                                                    m_api, MSG_PLANE_SHIP_ORDER, m_entries[m_selectedIndex].m_shipId,
                                                    m_id, "ll", SHIP_ORDER_FOLLOW, m_entries[playerIdx].m_shipId);
                                            break;
                                        }
                                        case SQUAD_ACTION_DESTROY:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            break;
                                        case SQUAD_ACTION_CAPTURE:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            break;
                                        case SQUAD_ACTION_RUN_AWAY:
                                            m_uiMode = 1;
                                            SetSquadActive(0);
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_PLANE_SHIP_ORDER,
                                                                          m_entries[m_selectedIndex].m_shipId, m_id,
                                                                          "l", SHIP_ORDER_RUN_AWAY);
                                            break;
                                        default:
                                            return 0;
                                    }
                                    break;
                                case 3:
                                {
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb",
                                                                  -1, 0);
                                    m_uiMode = 1;
                                    SetSquadActive(0);
                                    if (m_selectedIndex != FindPlayerIndex())
                                    {
                                        switch (m_entries[m_selectedIndex].m_data.m_actionIndex)
                                        {
                                            case SQUAD_ACTION_DESTROY:
                                                targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                                if (targetObj)
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_PLANE_SHIP_ORDER,
                                                                                  m_entries[m_selectedIndex].m_shipId,
                                                                                  m_id, "ll", SHIP_ORDER_ATTACK,
                                                                                  targetObj->m_profile.m_nodeHandle);
                                                break;
                                            case SQUAD_ACTION_CAPTURE:
                                                targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                                if (targetObj)
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_PLANE_SHIP_ORDER,
                                                                                  m_entries[m_selectedIndex].m_shipId,
                                                                                  m_id, "ll", SHIP_ORDER_ATTACK,
                                                                                  targetObj->m_profile.m_nodeHandle);
                                                break;
                                        }
                                    }
                                    if (m_selectedIndex == FindPlayerIndex())
                                    {
                                        if (m_commandIndex == SQUAD_COMMAND_SAIL_TO)
                                        {
                                            targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                            if (targetObj)
                                            {
                                                entity = (GAME_ENTITY *)m_api->GetEntity(
                                                    m_entries[m_selectedIndex].m_data.m_target->m_profile.m_nodeHandle);
                                                if (entity)
                                                {
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(
                                                        m_api, MSG_ENGINE_SET_EXCLUSIVE_ENTITY, 0, 2, "s",
                                                        strlen("skip_time") + 1, "skip_time");
                                                    if (entity->m_serviceId
                                                        == m_api->FindResourceHandle("ship", "ship"))
                                                        (VAPI_SEND_MESSAGE_OF(m_api))(
                                                            m_api, MSG_PLANE_SHIP_ORDER, 3, 0, "ll", SHIP_ORDER_SAIL_TO,
                                                            targetObj->m_profile.m_nodeHandle);
                                                    else
                                                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_PLANE_SHIP_ORDER, 3, 0,
                                                                                      "ll", SHIP_ORDER_REGROUP, -1);
                                                }
                                            }
                                        }
                                    }
                                    break;
                                }
                                default:
                                    return 0;
                            }
                            break;
                        default:
                            return 0;
                    }
                }
                else
                {
                    m_uiMode = 1;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb", -1, 0);
                    SetSquadActive(0);
                }
                break;
            case WM_KEYUP:
                if (((KEY_TABLE *)g_keyTable)->Find(0, wParam) == 21)
                    m_hideInterface = 0;
                break;
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlProcessMessageArgs);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlProcessMessageArgs);
        throw;
    }
}

long SQUAD_CONTROL::Realize(dword DeltaTime, long viewport_code)
{
    int size[2];
    dword stateFlags;
    RECT statusPanel;
    int renderStateIds[SQC_RENDER_STATE_COUNT];
    BOOL canCommand;
    RECT itemBox;
    RECT cellRect;
    int prevStates[8];
    RECT shipStatusBounds;
    int k;
    int stateParams[SQC_RENDER_STATE_COUNT];
    int inactiveTotal;
    PLAYER *playerObj;
    try
    {
        if (m_hideInterface)
            return 0;

        renderStateIds[0] = 23;
        renderStateIds[1] = 27;
        renderStateIds[2] = 18;
        renderStateIds[3] = 17;
        stateParams[0] = 8;
        stateParams[1] = 0;
        stateParams[2] = 1;
        stateParams[3] = 1;
        for (k = 0; k < (int)(SQC_RENDER_STATE_COUNT); ++k)
        {
            prevStates[k + 4] = (int)m_renderService->GetRenderState(renderStateIds[k], (dword)&prevStates[k]);
            m_renderService->SetRenderState(renderStateIds[k], stateParams[k]);
        }
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

        playerObj = m_playerShip;
        stateFlags = playerObj ? playerObj->m_pointers.m_stateFlags : 0;
        canCommand = 0;
        if ((stateFlags & 2) != 0 && (stateFlags & 0x40) != 0)
            canCommand = 1;
        if ((stateFlags & 4) != 0)
            canCommand = 1;
        if ((stateFlags & 0x10) != 0 && (stateFlags & 0x40) != 0)
            canCommand = 1;

        m_api->GetScreenSize(size);
        statusPanel.left = 5;
        statusPanel.bottom = size[1] - 5;
        statusPanel.right = 69;
        statusPanel.top = statusPanel.bottom - 50;
        itemBox = statusPanel;
        cellRect = statusPanel;

        if (m_uiMode == 1)
        {
            inactiveTotal = 0;
            for (k = 0; k < m_shipCount; ++k)
            {
                if (!m_entries[k].m_active)
                    ++inactiveTotal;
            }
            OffsetRect(&cellRect, size[0] - 66 * inactiveTotal - 5, 0);
            for (k = 0; k < m_shipCount; ++k)
            {
                if (m_entries[k].m_ship == m_playerShip)
                {
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, itemBox.left, itemBox.top - 22);
                    m_entries[k].m_data.Draw(&itemBox);
                    m_entries[k].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&itemBox, 66, 0);
                }
            }
            for (k = 0; k < m_shipCount; ++k)
            {
                if (m_entries[k].m_active)
                {
                    if (m_entries[k].m_ship == m_playerShip)
                        continue;
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, itemBox.left, itemBox.top - 22);
                    m_entries[k].m_data.Draw(&itemBox);
                    m_entries[k].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&itemBox, 66, 0);
                }
                else if (m_viewMode == 1)
                {
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, cellRect.left, cellRect.top - 22);
                    m_entries[k].m_data.Draw(&cellRect);
                    if (m_hasSpyglass)
                        m_entries[k].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&cellRect, 66, 0);
                }
            }
        }
        if (!m_viewMode)
        {
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 256;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, size[0] - 261, size[1] - 55);
            m_shipInfo.Draw(&statusPanel);
        }
        if (m_uiMode == 4)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&statusPanel);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 71, size[1] - 55);
            for (k = 0; k < (int)(SQUAD_ACTION_COUNT); ++k)
            {
                m_actionIcons[k].Draw(&statusPanel);
                OffsetRect(&statusPanel, 66, 0);
            }
        }
        if (m_uiMode == 5)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&statusPanel);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 71, size[1] - 55);
            playerObj = m_playerShip;
            for (k = 0; k < SQUAD_COMMAND_COUNT; ++k)
            {
                if (playerObj)
                {
                    canCommand = 0;
                    stateFlags = playerObj->m_pointers.m_stateFlags;
                    switch (k)
                    {
                        case 0:
                            if (stateFlags & 1)
                                canCommand = 1;
                            break;
                        case 1:
                            if ((stateFlags & 2) && (stateFlags & 0x40))
                                canCommand = 1;
                            break;
                        case 2:
                            if (stateFlags & 4)
                                canCommand = 1;
                            break;
                        case 3:
                            if (CountInactive())
                                canCommand = 1;
                            break;
                        case 4:
                            if ((stateFlags & 0x10) && (stateFlags & 0x40))
                                canCommand = 1;
                            break;
                        default:
                            break;
                    }
                }
                if (!canCommand)
                    continue;
                m_commandIcons[k].Draw(&statusPanel);
                OffsetRect(&statusPanel, 66, 0);
            }
        }
        if (m_uiMode == 3)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&statusPanel);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 71, size[1] - 55);
            if (m_selectedIndex == FindPlayerIndex())
                m_commandIcons[m_commandIndex].Draw(&statusPanel);
            else
                m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].Draw(&statusPanel);
            memset(&statusPanel, 0, sizeof(statusPanel));
            statusPanel.right = 64;
            statusPanel.bottom = 50;
            OffsetRect(&statusPanel, 140, size[1] - 55);
            for (k = 0; k < m_shipCount; ++k)
            {
                if (!m_entries[k].m_active)
                {
                    if ((dword)m_entries[k].m_ship == (dword)m_entries[m_selectedIndex].m_data.m_target)
                    {
                        m_entries[k].m_data.SetSelected(1);
                        m_entries[k].m_icon.SetState(1);
                    }
                    else
                    {
                        m_entries[k].m_data.SetSelected(0);
                        m_entries[k].m_icon.SetState(0);
                    }
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, statusPanel.left, statusPanel.top - 22);
                    m_entries[k].m_data.Draw(&statusPanel);
                    if (m_hasSpyglass)
                        m_entries[k].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&statusPanel, 66, 0);
                }
            }
        }
        if (m_showCommand)
        {
            if (m_uiMode == 5 || m_uiMode == 4)
            {
                memset(&statusPanel, 0, sizeof(statusPanel));
                statusPanel.right = 130;
                statusPanel.bottom = 20;
                OffsetRect(&statusPanel, 71, size[1] - 77);
                m_command.Draw(&statusPanel);
            }
        }
        for (k = 0; k < (int)(SQC_RENDER_STATE_COUNT); ++k)
        {
            if (!prevStates[k + 4])
                m_renderService->SetRenderState(renderStateIds[k], prevStates[k]);
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlRealize);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlRealize);
        throw;
    }
}
