#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SQUAD_CONTROL;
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
        m_dispatch = (SQC_DISPATCH *)m_api->GetCoreInterface(0xFFFFFFFF);
        if (!m_dispatch)
            return 0;
        m_hideInterface = 0;
        g_keyTable = (KEY_TABLE *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 0xBD4, 3, 0, 0));
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;
        m_flags |= 1;
        m_playerShip = (PLAYER *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 0xBC5, 5, m_id, 0));
        m_currentShip = (dword)m_playerShip;
        m_rebuildList = 0;
        unk_658A0 = 0;
        unk_6682C = 0;
        m_showCommand = 1;
        m_shipCount = 0;
        m_uiMode = 1;
        m_api->SetEvent(1, m_id, 1, 15, 4);
        m_api->SetEvent(1, m_id, 2, 15, 4);
        m_api->SetEvent(1, m_id, 1, 15, 8);
        m_api->SetEvent(1, m_id, 2, 15, 8);
        m_api->SetWatcher(1, m_id, 1);
        m_shipInfo.Init(m_api, m_renderService);
        m_shipInfo.SetSystem((PLAYER *)m_playerShip);
        m_command.Setup(m_api, m_renderService);
        m_command.SetText(g_commandText[0]);
        m_actionIcons[0].Setup(m_api, m_renderService, g_strIconFollowMe);
        m_actionIcons[1].Setup(m_api, m_renderService, g_strIconDestroy);
        m_actionIcons[2].Setup(m_api, m_renderService, g_strIconBoard);
        m_actionIcons[3].Setup(m_api, m_renderService, g_strIconRunaway);
        m_commandIcons[0].Setup(m_api, m_renderService, g_strIconMap);
        m_commandIcons[1].Setup(m_api, m_renderService, g_strIconTown);
        m_commandIcons[2].Setup(m_api, m_renderService, g_strIconBoard_2);
        m_commandIcons[3].Setup(m_api, m_renderService, g_strIconChase);
        m_commandIcons[4].Setup(m_api, m_renderService, g_strIconAssault);

        RECT rc;
        rc.left = 0;
        rc.top = 0;
        rc.right = 64;
        rc.bottom = 50;
        OffsetRect(&rc, 5, 5);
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
        m_quadTime.SetupEx(m_renderService->LoadTextureResource((dword)g_strIconsTimeActiveTf), rc, m_renderService,
                           imageRect, sourceArea);

        rc.left = 0;
        rc.top = 0;
        rc.right = 30;
        rc.bottom = 16;
        OffsetRect(&rc, 48, 42);
        sourceArea.left = 0;
        sourceArea.top = 0;
        sourceArea.right = 30;
        sourceArea.bottom = 16;
        imageRect.left = 0;
        imageRect.top = 0;
        imageRect.right = 32;
        imageRect.bottom = 16;

        m_commandIndex = 0;
        m_commandIcons[0].SetActive(1);
        m_hasSpyglass = 0;
        m_viewMode = 0;
        PLAYER *shipPtr = m_playerShip;
        if (shipPtr)
        {
            for (i = 0; i < 3; ++i)
            {
                if (shipPtr->GetItemCountByName(g_glassNames[i]))
                {
                    m_hasSpyglass = 1;
                    break;
                }
            }
            m_viewMode = shipPtr->m_shipSkills.m_viewMode;
        }

        m_markerHandle = m_api->CreateEntityDefault(g_strMarker, 128, 0);
        ENGINE_CONFIG *configData = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (!configData)
            return 0;

        LOCALIZED_PATH *resolver = new LOCALIZED_PATH(g_pathSuffix, g_pathPrefix, configData->language);
        if (!resolver)
            return 0;
        char infoBuf[256];

        for (i = 0; i < 4; ++i)
        {
            g_actionText[i][0] = 0;
            resolver->ResolveKey(g_actionText[i], g_actionNames[i]);
        }
        for (i = 0; i < 5; ++i)
        {
            g_commandText[i][0] = 0;
            resolver->ResolveKey(g_commandText[i], g_commandNames[i]);
        }
        m_command.SetText(g_commandText[0]);
        resolver->ResolveKey(infoBuf, g_strInfoBar);
        m_shipInfo.SetFormat(infoBuf);
        delete resolver;
        return 1;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Init(void * _API)");
        throw;
    }
}

long SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)
{
    try
    {
        MESSAGE_CURSOR_PTR cursor;
        MESSAGE_HEAD head;
        long entityId;
        if (pMData)
        {
            cursor.words = &((MESSAGE_CURSOR *)pMData)->head.id;
            head = ((MESSAGE_CURSOR *)pMData)->head;
            cursor.words += 4;
            switch (head.type)
            {
                case 0x0E:
                    DELALL_sco();
                    ADDALL_sco();
                    m_selectedIndex = FindPlayerIndex();
                    return 0;
                case 0x15:
                    switch (head.command)
                    {
                        case 1:
                            entityId = (long)*cursor.words++;
                            entityId = (long)*cursor.words++;
                            ADD_sco(entityId);
                            return 0;
                        case 2:
                            entityId = (long)*cursor.words++;
                            entityId = (long)*cursor.words++;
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
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)");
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
                SQC_ENTITY *entityInfo = (SQC_ENTITY *)m_api->GetEntity(m_entries[entryNumber].m_shipId);
                if (!entityInfo)
                {
                    DEL_sco(m_entries[entryNumber].m_shipId);
                    continue;
                }
                m_entries[entryNumber].m_ship = entityInfo->m_ship;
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
                    m_renderService->LoadTextureResource((dword)g_strIconsShipStatusTf_2), targetRect, m_renderService,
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
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Execute(DWORD DeltaTime)");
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
        SQC_ENTITY *entity;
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
                            flags = m_viewMode << 8;
                            flags |= ship->m_shipSkills.m_viewState & 0xFFFF00FF;
                            if (ship)
                                ship->m_shipSkills.m_viewState = flags;
                            break;
                        }
                        case 14:
                            ship = m_playerShip;
                            if (ship)
                            {
                                flags = ship->m_stateFlags;
                                if (flags & 4)
                                {
                                    targetObj = ship->m_targetShip;
                                    messagePtr = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                                        m_api, 2007, ship->m_profile.m_nodeHandle, 0, g_strFormatLl, 5,
                                        targetObj->m_profile.m_nodeHandle);
                                    planeEntity = (Entity *)m_api->GetEntity(m_api->FindEntityByName(g_strPlane, 0));
                                    if (planeEntity)
                                        planeEntity->ProcessMessage((LPBYTE)messagePtr);
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS,
                                                                  strlen(g_strAbordageLoader_2) + 1,
                                                                  g_strAbordageLoader);
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, 3, 0, g_strFormatLl_2,
                                                                  ship->m_profile.m_nodeHandle,
                                                                  targetObj->m_profile.m_nodeHandle);
                                    m_soundService->PlaySoundByName(g_strGotoBoard, 0, 0);
                                }
                                else if ((flags & 2) && (flags & 0x40))
                                {
                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                    eventBuf[16] = 2;
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0, g_strFormatS_2, 72,
                                                                       eventBuf);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3022, 5, 0, g_strFormatS_3,
                                                                       strlen(g_strGotoTown_2) + 1, g_strGotoTown);
                                }
                                else if ((flags & 0x10) && (flags & 0x40))
                                {
                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                    eventBuf[16] = 8;
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0, g_strFormatS_4, 72,
                                                                       eventBuf);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3022, 5, 0, g_strFormatS_5,
                                                                       strlen(g_strGotoTown_4) + 1, g_strGotoTown_3);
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
                                        case 0:
                                            (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3001, 5, 0, g_strFormatSs,
                                                                               strlen(g_strMap_4) + 1, g_strMap_3,
                                                                               strlen(g_strMap_2) + 1, g_strMap);
                                            (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3022, 5, 0, g_strFormatS_6,
                                                                               strlen(g_strGotoMap_2) + 1,
                                                                               g_strGotoMap);
                                            break;
                                        case 1:
                                        {
                                            ship = m_playerShip;
                                            if (ship)
                                            {
                                                flags = ship->m_stateFlags;
                                                if (flags & 2)
                                                {
                                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                                    eventBuf[16] = 2;
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0,
                                                                                       g_strFormatS_7, 72, eventBuf);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, 3022, 5, 0, g_strFormatS_8,
                                                        strlen(g_strGotoTown_6) + 1, g_strGotoTown_5);
                                                }
                                            }
                                            break;
                                        }
                                        case 2:
                                            ship = m_playerShip;
                                            targetObj = ship->m_targetShip;
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS_9,
                                                                          strlen(g_strAbordageLoader_4) + 1,
                                                                          g_strAbordageLoader_3);
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, 3, 0, g_strFormatLl_3,
                                                                          ship->m_profile.m_nodeHandle,
                                                                          targetObj->m_profile.m_nodeHandle);
                                            m_soundService->PlaySoundByName(g_strGotoBoard_2, 0, 0);
                                            break;
                                        case 3:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            SetSquadActive(1);
                                            break;
                                        case 4:
                                        {
                                            m_uiMode = 1;
                                            ship = m_playerShip;
                                            if (ship)
                                            {
                                                dword stateFlags = ship->m_stateFlags;
                                                if (stateFlags & 0x10)
                                                {
                                                    memcpy(eventBuf, &ship->m_profile.m_location, sizeof(eventBuf));
                                                    eventBuf[16] = 8;
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0,
                                                                                       g_strFormatS_10, 72, eventBuf);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                                    (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                        m_dispatch, 3022, 5, 0, g_strFormatS_11,
                                                        strlen(g_strGotoTown_8) + 1, g_strGotoTown_7);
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
                                        case 0:
                                        {
                                            m_uiMode = 1;
                                            SetSquadActive(0);
                                            playerIdx = FindPlayerIndex();
                                            if (playerIdx >= 0)
                                                (VAPI_SEND_MESSAGE_OF(m_api))(
                                                    m_api, 2007, m_entries[m_selectedIndex].m_shipId, m_id,
                                                    g_strFormatLl_4, 2, m_entries[playerIdx].m_shipId);
                                            break;
                                        }
                                        case 1:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            break;
                                        case 2:
                                            m_uiMode = 3;
                                            SelectNextShip();
                                            break;
                                        case 3:
                                            m_uiMode = 1;
                                            SetSquadActive(0);
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007,
                                                                          m_entries[m_selectedIndex].m_shipId, m_id,
                                                                          g_strFormatL, 0);
                                            break;
                                        default:
                                            return 0;
                                    }
                                    break;
                                case 3:
                                {
                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_markerHandle, 0, g_strFormatLb_2, -1, 0);
                                    m_uiMode = 1;
                                    SetSquadActive(0);
                                    if (m_selectedIndex != FindPlayerIndex())
                                    {
                                        switch (m_entries[m_selectedIndex].m_data.m_actionIndex)
                                        {
                                            case 1:
                                                targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                                if (targetObj)
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(
                                                        m_api, 2007, m_entries[m_selectedIndex].m_shipId, m_id,
                                                        g_strFormatLl_5, 5, targetObj->m_profile.m_nodeHandle);
                                                break;
                                            case 2:
                                                targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                                if (targetObj)
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(
                                                        m_api, 2007, m_entries[m_selectedIndex].m_shipId, m_id,
                                                        g_strFormatLl_6, 5, targetObj->m_profile.m_nodeHandle);
                                                break;
                                        }
                                    }
                                    if (m_selectedIndex == FindPlayerIndex())
                                    {
                                        if (m_commandIndex == 3)
                                        {
                                            targetObj = (PLAYER *)m_entries[m_selectedIndex].m_data.m_target;
                                            if (targetObj)
                                            {
                                                entity = (SQC_ENTITY *)m_api->GetEntity(
                                                    m_entries[m_selectedIndex].m_data.m_target->m_profile.m_nodeHandle);
                                                if (entity)
                                                {
                                                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS_12,
                                                                                  strlen(g_strSkipTime_2) + 1,
                                                                                  g_strSkipTime);
                                                    if (entity->unk_08
                                                        == m_api->FindResourceHandle(g_strShip_2, g_strShip))
                                                        (VAPI_SEND_MESSAGE_OF(m_api))(
                                                            m_api, 2007, 3, 0, g_strFormatLl_7, 8,
                                                            targetObj->m_profile.m_nodeHandle);
                                                    else
                                                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, 3, 0,
                                                                                      g_strFormatLl_8, 7, 0xFFFFFFFF);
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
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_markerHandle, 0, g_strFormatLb, -1, 0);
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
        ((LOG *)g_logObject)
            ->AppendTrace((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)
            ->AppendTrace((void *)"SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

long SQUAD_CONTROL::Realize(dword DeltaTime, long viewport_code)
{
    int size[2];
    dword stateFlags;
    RECT statusPanel;
    int renderStateIds[4];
    BOOL canCommand;
    RECT itemBox;
    RECT cellRect;
    int prevStates[8];
    RECT shipStatusBounds;
    int k;
    int stateParams[4];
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
        for (k = 0; k < 4; ++k)
        {
            prevStates[k + 4] = (int)m_renderService->GetRenderState(renderStateIds[k], (dword)&prevStates[k]);
            m_renderService->SetRenderState(renderStateIds[k], stateParams[k]);
        }
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

        playerObj = m_playerShip;
        stateFlags = playerObj->m_stateFlags;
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
            for (k = 0; k < 4; ++k)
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
            for (k = 0; k < 5; ++k)
            {
                if (playerObj)
                {
                    canCommand = 0;
                    stateFlags = playerObj->m_stateFlags;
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
        for (k = 0; k < 4; ++k)
        {
            if (!prevStates[k + 4])
                m_renderService->SetRenderState(renderStateIds[k], prevStates[k]);
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
}
