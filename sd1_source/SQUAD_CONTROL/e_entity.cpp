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

dword SQUAD_CONTROL::Init(void *_API)
{
    m_api = (VAPI *)_API;
    if (!m_api)
        return 0;
    g_logObject = m_api->GetLog();
    try
    {
        int i;
        m_dispatch = (SQC_DISPATCH *)m_api->GetCoreInterface(0xFFFFFFFF);
        if (!m_dispatch)
            return 0;
        m_hideInterface = 0;
        g_keyTable = (void *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 0xBD4, 3, 0, 0));
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;
        m_flags |= 1;
        m_playerShip = (SQC_SHIP_OBJECT *)((VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 0xBC5, 5, m_id, 0));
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
        m_shipInfo.SetSystem((SQC_SYSTEM *)m_playerShip);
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
        SQC_SHIP_OBJECT *shipPtr = m_playerShip;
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
            m_viewMode = shipPtr->m_viewMode;
        }

        m_markerHandle = m_api->CreateEntityDefault(g_strMarker, 128, 0);
        SQC_GAME_INFO *configData = (SQC_GAME_INFO *)m_api->GetGameConfig();
        if (!configData)
            return 0;

        SQC_PATH *resolver = new SQC_PATH(g_pathSuffix, g_pathPrefix, configData->m_language);
        if (!resolver)
            return 0;
        char infoBuf[256];

        for (i = 0; i < 4; ++i)
        {
            g_actionText[i][0] = 0;
            resolver->GetString(g_actionText[i], g_actionNames[i]);
        }
        for (i = 0; i < 5; ++i)
        {
            g_commandText[i][0] = 0;
            resolver->GetString(g_commandText[i], g_commandNames[i]);
        }
        m_command.SetText(g_commandText[0]);
        resolver->GetString(infoBuf, g_strInfoBar);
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

dword SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)
{
    try
    {
        SQC_MESSAGE_CURSOR cursor;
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

dword SQUAD_CONTROL::Execute(dword DeltaTime)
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
                m_entries[entryNumber].m_ship->m_id = m_entries[entryNumber].m_shipId;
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

                SQC_SHIP_OBJECT *ownerShip = m_playerShip;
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

dword SQUAD_CONTROL::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        UpdateCommandState();
        if (iMsg == WM_KEYDOWN)
        {
            if (wParam == VK_ESCAPE)
            {
                m_uiMode = 1;
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_markerHandle, 0, g_strFormatLb, -1, 0);
                SetSquadActive(0);
            }
            else
            {
                if (wParam == 'g')
                    m_hideInterface = (m_hideInterface == 0);
                switch (((SQC_KEY_TABLE *)g_keyTable)->Find(0, wParam))
                {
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
                                break;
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
                                    m_command.SetText(g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
                                }
                                SetSquadActive(1);
                                break;
                            case 3:
                            {
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_markerHandle, 0, g_strFormatLb_2, -1, 0);
                                m_uiMode = 1;
                                SetSquadActive(0);
                                int selectedIndex = m_selectedIndex;
                                if (selectedIndex != FindPlayerIndex())
                                {
                                    SQC_ENTRY &entry = m_entries[selectedIndex];
                                    if (entry.m_data.m_actionIndex == 1)
                                    {
                                        SQC_SHIP_OBJECT *target = (SQC_SHIP_OBJECT *)entry.m_data.m_target;
                                        if (target)
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, entry.m_shipId, m_id,
                                                                          g_strFormatLl_5, 5, target->m_id);
                                    }
                                    else if (entry.m_data.m_actionIndex == 2)
                                    {
                                        SQC_SHIP_OBJECT *target = (SQC_SHIP_OBJECT *)entry.m_data.m_target;
                                        if (target)
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, entry.m_shipId, m_id,
                                                                          g_strFormatLl_6, 5, target->m_id);
                                    }
                                }
                                int currentIndex = m_selectedIndex;
                                if (currentIndex == FindPlayerIndex() && m_commandIndex == 3)
                                {
                                    SQC_SHIP_OBJECT *target =
                                        (SQC_SHIP_OBJECT *)m_entries[currentIndex].m_data.m_target;
                                    if (target)
                                    {
                                        SQC_ENTITY *shipEntity = (SQC_ENTITY *)m_api->GetEntity(target->m_id);
                                        if (shipEntity)
                                        {
                                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS_12,
                                                                          strlen(g_strSkipTime_2) + 1, g_strSkipTime);
                                            dword shipServiceId = m_api->FindResourceHandle(g_strShip_2, g_strShip);
                                            if (shipEntity->unk_08 == shipServiceId)
                                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, 3, 0, g_strFormatLl_7, 8,
                                                                              target->m_id);
                                            else
                                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, 3, 0, g_strFormatLl_8, 7,
                                                                              0xFFFFFFFF);
                                        }
                                    }
                                }
                                break;
                            }
                            case 4:
                                switch (m_entries[m_selectedIndex].m_data.m_actionIndex)
                                {
                                    case 0:
                                    {
                                        m_uiMode = 1;
                                        SetSquadActive(0);
                                        int playerIndex = FindPlayerIndex();
                                        if (playerIndex >= 0)
                                            (VAPI_SEND_MESSAGE_OF(m_api))(
                                                m_api, 2007, m_entries[m_selectedIndex].m_shipId, m_id, g_strFormatLl_4,
                                                2, m_entries[playerIndex].m_shipId);
                                        break;
                                    }
                                    case 1:
                                    case 2:
                                        m_uiMode = 3;
                                        SelectNextShip();
                                        SetSquadActive(1);
                                        break;
                                    case 3:
                                        m_uiMode = 1;
                                        SetSquadActive(0);
                                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2007, m_entries[m_selectedIndex].m_shipId,
                                                                      m_id, g_strFormatL, 0);
                                        break;
                                    default:
                                        return 0;
                                }
                                break;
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
                                                                           strlen(g_strGotoMap_2) + 1, g_strGotoMap);
                                        break;
                                    case 1:
                                    {
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        if (ship)
                                        {
                                            dword flags = ship->m_stateFlags;
                                            if (flags & 2)
                                            {
                                                int eventBuf[18];
                                                memcpy(eventBuf, ship->m_location, sizeof(eventBuf));
                                                eventBuf[16] = 2;
                                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0,
                                                                                   g_strFormatS_7, 72, eventBuf);
                                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(
                                                    m_dispatch, 3022, 5, 0, g_strFormatS_8, strlen(g_strGotoTown_6) + 1,
                                                    g_strGotoTown_5);
                                            }
                                        }
                                        break;
                                    }
                                    case 2:
                                    {
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        SQC_SHIP_OBJECT *target = ship ? ship->m_targetShip : 0;
                                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS_9,
                                                                      strlen(g_strAbordageLoader_4) + 1,
                                                                      g_strAbordageLoader_3);
                                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, 3, 0, g_strFormatLl_3, ship->m_id,
                                                                      target ? target->m_id : 0);
                                        m_soundService->PlaySoundByName(g_strGotoBoard_2, 0, 0);
                                        break;
                                    }
                                    case 3:
                                        m_uiMode = 3;
                                        SelectNextShip();
                                        SetSquadActive(1);
                                        break;
                                    case 4:
                                    {
                                        m_uiMode = 1;
                                        SQC_SHIP_OBJECT *ship = m_playerShip;
                                        if (ship)
                                        {
                                            dword flags = ship->m_stateFlags;
                                            if (flags & 0x10)
                                            {
                                                int eventBuf[18];
                                                memcpy(eventBuf, ship->m_location, sizeof(eventBuf));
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
                            default:
                                return 0;
                        }
                        break;
                    case 14:
                    {
                        SQC_SHIP_OBJECT *ship = m_playerShip;
                        if (ship)
                        {
                            dword flags = ship->m_stateFlags;
                            if (flags & 4)
                            {
                                SQC_SHIP_OBJECT *target = ship->m_targetShip;
                                dword messagePtr = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                                    m_api, 2007, ship->m_id, 0, g_strFormatLl, 5, target ? target->m_id : 0);
                                dword planeId = m_api->FindEntityByName(g_strPlane, 0);
                                Entity *plane = (Entity *)m_api->GetEntity(planeId);
                                if (plane)
                                    plane->ProcessMessage((LPBYTE)messagePtr);
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 17, 0, 2, g_strFormatS,
                                                              strlen(g_strAbordageLoader_2) + 1, g_strAbordageLoader);
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, 3, 0, g_strFormatLl_2, ship->m_id,
                                                              target ? target->m_id : 0);
                                m_soundService->PlaySoundByName(g_strGotoBoard, 0, 0);
                            }
                            else if ((flags & 2) && (flags & 0x40))
                            {
                                int eventBuf[18];
                                memcpy(eventBuf, ship->m_location, sizeof(eventBuf));
                                eventBuf[16] = 2;
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0, g_strFormatS_2, 72,
                                                                   eventBuf);
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3022, 5, 0, g_strFormatS_3,
                                                                   strlen(g_strGotoTown_2) + 1, g_strGotoTown);
                            }
                            else if ((flags & 0x10) && (flags & 0x40))
                            {
                                int eventBuf[18];
                                memcpy(eventBuf, ship->m_location, sizeof(eventBuf));
                                eventBuf[16] = 8;
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 8000, 5, 0, g_strFormatS_4, 72,
                                                                   eventBuf);
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3010, 5, 0, 0);
                                (VAPI_SEND_MESSAGE_OF(m_dispatch))(m_dispatch, 3022, 5, 0, g_strFormatS_5,
                                                                   strlen(g_strGotoTown_4) + 1, g_strGotoTown_3);
                            }
                        }
                        break;
                    }
                    case 19:
                    {
                        dword nextMode = m_viewMode + 1;
                        m_viewMode = nextMode;
                        if (nextMode >= 3)
                            m_viewMode = 0;
                        SQC_SHIP_OBJECT *ship = m_playerShip;
                        dword viewState = (m_viewMode << 8) | (ship->m_viewState & 0xFFFF00FF);
                        if (ship)
                            ship->m_viewState = viewState;
                        break;
                    }
                    case 21:
                        m_hideInterface = 1;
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
                    default:
                        return 0;
                }
            }
        }
        else if (iMsg == WM_KEYUP && ((SQC_KEY_TABLE *)g_keyTable)->Find(0, wParam) == 21)
        {
            m_hideInterface = 0;
        }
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
    return 0;
}

long SQUAD_CONTROL::Realize(dword DeltaTime, long viewport_code)
{
    int inactiveShipsTotal;
    SQC_SHIP_OBJECT *player;
    RECT shipStatusBounds;
    int i;
    int stateSettings[4];
    RECT shipItemBox;
    RECT rc;
    int stateHistory[8];
    BOOL isCommandAllowed;
    int renderStateIndices[4];
    RECT panelBox;
    dword flags;
    int size[2];
    try
    {
        if (m_hideInterface)
            return 0;

        renderStateIndices[0] = 23;
        renderStateIndices[1] = 27;
        renderStateIndices[2] = 18;
        renderStateIndices[3] = 17;
        stateSettings[0] = 8;
        stateSettings[1] = 0;
        stateSettings[2] = 1;
        stateSettings[3] = 1;
        for (i = 0; i < 4; ++i)
        {
            stateHistory[i + 4] = (int)m_renderService->GetRenderState(renderStateIndices[i], (dword)&stateHistory[i]);
            m_renderService->SetRenderState(renderStateIndices[i], stateSettings[i]);
        }
        m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
        m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

        player = m_playerShip;
        flags = player->m_stateFlags;
        isCommandAllowed = 0;
        if ((flags & 2) != 0 && (flags & 0x40) != 0)
            isCommandAllowed = 1;
        if ((flags & 4) != 0)
            isCommandAllowed = 1;
        if ((flags & 0x10) != 0 && (flags & 0x40) != 0)
            isCommandAllowed = 1;

        m_api->GetScreenSize(size);
        panelBox.left = 5;
        panelBox.bottom = size[1] - 5;
        panelBox.right = 69;
        panelBox.top = size[1] - 55;
        shipItemBox.left = 5;
        shipItemBox.top = size[1] - 55;
        shipItemBox.right = 69;
        shipItemBox.bottom = size[1] - 5;
        rc.left = 5;
        rc.top = size[1] - 55;
        rc.right = 69;
        rc.bottom = size[1] - 5;

        if (m_uiMode == 1)
        {
            inactiveShipsTotal = 0;
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_active)
                    ++inactiveShipsTotal;
            }
            OffsetRect(&rc, size[0] - 66 * inactiveShipsTotal - 5, 0);
            for (i = 0; i < m_shipCount; ++i)
            {
                if (m_entries[i].m_ship == m_playerShip)
                {
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, shipItemBox.left, shipItemBox.top - 22);
                    m_entries[i].m_data.Draw(&shipItemBox);
                    m_entries[i].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&shipItemBox, 66, 0);
                }
            }
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_active)
                {
                    if (m_viewMode == 1)
                    {
                        memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                        shipStatusBounds.right = 64;
                        shipStatusBounds.bottom = 20;
                        OffsetRect(&shipStatusBounds, rc.left, rc.top - 22);
                        m_entries[i].m_data.Draw(&rc);
                        if (m_hasSpyglass)
                            m_entries[i].m_icon.SetRect(&shipStatusBounds);
                        OffsetRect(&rc, 66, 0);
                    }
                    continue;
                }
                if (m_entries[i].m_ship == m_playerShip)
                    continue;
                memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                shipStatusBounds.right = 64;
                shipStatusBounds.bottom = 20;
                OffsetRect(&shipStatusBounds, shipItemBox.left, shipItemBox.top - 22);
                m_entries[i].m_data.Draw(&shipItemBox);
                m_entries[i].m_icon.SetRect(&shipStatusBounds);
                OffsetRect(&shipItemBox, 66, 0);
            }
        }
        if (!m_viewMode)
        {
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 256;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, size[0] - 261, size[1] - 55);
            m_shipInfo.Draw(&panelBox);
        }
        if (m_uiMode == 4)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&panelBox);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 71, size[1] - 55);
            for (i = 0; i < 4; ++i)
            {
                m_actionIcons[i].Draw(&panelBox);
                OffsetRect(&panelBox, 66, 0);
            }
        }
        if (m_uiMode == 5)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&panelBox);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 71, size[1] - 55);
            player = m_playerShip;
            for (i = 0; i < 5; ++i)
            {
                if (player)
                {
                    isCommandAllowed = 0;
                    flags = player->m_stateFlags;
                    switch (i)
                    {
                        case 0:
                            if (flags & 1)
                                isCommandAllowed = 1;
                            break;
                        case 1:
                            if ((flags & 2) && (flags & 0x40))
                                isCommandAllowed = 1;
                            break;
                        case 2:
                            if (flags & 4)
                                isCommandAllowed = 1;
                            break;
                        case 3:
                            if (CountInactive())
                                isCommandAllowed = 1;
                            break;
                        case 4:
                            if ((flags & 0x10) && (flags & 0x40))
                                isCommandAllowed = 1;
                            break;
                        default:
                            break;
                    }
                }
                if (!isCommandAllowed)
                    continue;
                m_commandIcons[i].Draw(&panelBox);
                OffsetRect(&panelBox, 66, 0);
            }
        }
        if (m_uiMode == 3)
        {
            memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
            shipStatusBounds.right = 64;
            shipStatusBounds.bottom = 20;
            OffsetRect(&shipStatusBounds, 5, size[1] - 77);
            m_entries[m_selectedIndex].m_icon.SetRect(&shipStatusBounds);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 5, size[1] - 55);
            m_entries[m_selectedIndex].m_data.Draw(&panelBox);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 71, size[1] - 55);
            if (m_selectedIndex == FindPlayerIndex())
                m_commandIcons[m_commandIndex].Draw(&panelBox);
            else
                m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].Draw(&panelBox);
            memset(&panelBox, 0, sizeof(panelBox));
            panelBox.right = 64;
            panelBox.bottom = 50;
            OffsetRect(&panelBox, 140, size[1] - 55);
            for (i = 0; i < m_shipCount; ++i)
            {
                if (!m_entries[i].m_active)
                {
                    if ((dword)m_entries[i].m_ship == m_entries[m_selectedIndex].m_data.m_target)
                    {
                        m_entries[i].m_data.SetSelected(1);
                        m_entries[i].m_icon.SetState(1);
                    }
                    else
                    {
                        m_entries[i].m_data.SetSelected(0);
                        m_entries[i].m_icon.SetState(0);
                    }
                    memset(&shipStatusBounds, 0, sizeof(shipStatusBounds));
                    shipStatusBounds.right = 64;
                    shipStatusBounds.bottom = 20;
                    OffsetRect(&shipStatusBounds, panelBox.left, panelBox.top - 22);
                    m_entries[i].m_data.Draw(&panelBox);
                    if (m_hasSpyglass)
                        m_entries[i].m_icon.SetRect(&shipStatusBounds);
                    OffsetRect(&panelBox, 66, 0);
                }
            }
        }
        if (m_showCommand)
        {
            if (m_uiMode == 5 || m_uiMode == 4)
            {
                memset(&panelBox, 0, sizeof(panelBox));
                panelBox.right = 130;
                panelBox.bottom = 20;
                OffsetRect(&panelBox, 71, size[1] - 77);
                m_command.Draw(&panelBox);
            }
        }
        for (i = 0; i < 4; ++i)
        {
            if (!stateHistory[i + 4])
                m_renderService->SetRenderState(renderStateIndices[i], stateHistory[i]);
        }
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
    return 0;
}
