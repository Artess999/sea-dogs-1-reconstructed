#include <windows.h>
#include "camera.h"
#include <stdio.h>
#include <string.h>
#include "SEA_SECTOR.h"
#include "player_types.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SEA_SECTOR;
}

SEA_SECTOR::SEA_SECTOR()
{
    m_id = 0;
    m_serviceId = 0;
    m_flags = 0;
    m_shipData = 0;
    m_api = 0;
    m_event = 0;
    m_renderService = 0;
    m_secondaryService = 0;
    m_seaReleasePending = 0;
    m_timerActive = 0;
    m_timerElapsed = 0;
    m_shelfHandle = 0;
    m_viewHandle = 0;
    m_navigatorHandle = 0;
    m_cameraHandle = 0;
    m_planeHandle = 0;
}

SEA_SECTOR::~SEA_SECTOR()
{
    if (!m_api)
    {
        return;
    }
    m_api->DeleteEntity(m_api->FindEntityByName("alphablender", 0));
    m_api->DeleteEntity(m_api->FindEntityByName("explosion_x", 0));
    m_api->DeleteEntity(m_api->FindEntityByName("fountain", 0));
    m_api->DeleteEntity(m_api->FindEntityByName("fish", 0));
    m_api->UnloadByName("ballistic", 0);
    m_api->UnloadByName("canclouds", 0);
    m_api->UnloadByName("explosion", 0);
}

BOOL SEA_SECTOR::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_event = (void *)m_api->GetCoreInterface(-1);

    if (!m_event)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_renderService)
        return 0;

    m_renderService->SetGamma(0.05f);

    m_secondaryService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    if (!m_secondaryService)
        return 0;

    m_api->SetWatcher(1, m_id, 0);

    long screenData[6];
    m_flags = 1;
    m_api->GetScreenSize(screenData);

    m_api->CreateEntityDefault("alphablender", 0x2D, 0);

    if ((long)m_api->FindEntityByName("explosion_x", 0) == -1)
        m_api->CreateEntityDefault("explosion_x", 0x2D, 0);

    m_cameraHandle = m_api->CreateEntityDefault("camera_follow", 0x200, 0);

    screenData[3] = 0;
    screenData[4] = 0;
    screenData[5] = 0;

    ENGINE_CAMERA_RECORD view;
    view.m_rect.left = 0;
    view.m_rect.right = screenData[0];
    view.m_flags = 0x0D;
    view.m_rect.top = 0;
    view.m_rect.bottom = screenData[1];
    view.m_fov = 1.2f;
    view.m_entityA = m_cameraHandle;
    view.m_entityB = -1;
    m_viewHandle = m_api->AddCamera(&view);

    if ((long)m_api->CreateEntityDefault("sea", 0x20, 0) <= 0)
    {
        FILE *errorFile = fopen("errors.err", "a");

        if (errorFile)
        {
            fprintf(errorFile, "sea_id < 0\n");
            fclose(errorFile);
        }
    }

    m_shelfHandle = m_api->CreateEntityDefault("shelf", 2, 0);
    m_api->CreateEntityDefault("touch", 5, 0);
    m_planeHandle = m_api->CreateEntityDefault("plane", 5, 0);

    m_api->GetEntity(m_api->CreateEntityDefault("coordinator", 0, 0));

    m_api->CreateEntityDefault("sky", 4, 0);

    m_api->GetEntity(m_api->CreateEntityDefault("sun", 5, 0));

    m_navigatorHandle = m_api->CreateEntityDefault("navigator", 0x100, 0);

    GAME_ENTITY *navigator = (GAME_ENTITY *)m_api->GetEntity(m_navigatorHandle);

    if (navigator)
        navigator->m_owner = (PLAYER *)m_shipData;

    m_api->CreateEntityDefault("squad_control", 0x1FE, 0);
    m_api->CreateEntityDefault("fountain", 0x32, 0);
    m_api->CreateEntityDefault("fish", 3, 0);

    m_api->OpenResourceByName("ballistic", 0);
    m_api->OpenResourceByName("canclouds", 0);
    m_api->OpenResourceByName("explosion", 0);

    m_seaReleasePending = 1;
    m_timerActive = 1;
    m_timerElapsed = 0;
    m_api->SetLayerFlags((dword)m_api->GetLayerId(), 1);

    return 1;
}

dword SEA_SECTOR::f2(dword delta)
{
    m_api = (VAPI *)delta;

    if (!delta)
        return 0;

    m_flags = 1;
    return 1;
}

long SEA_SECTOR::Execute(dword delta)
{
    if (m_seaReleasePending)
    {
        m_secondaryService->PlaySoundByName("sea", 0, 1);
        m_seaReleasePending = 0;
    }

    m_timerElapsed = (long)m_timerElapsed + (long)delta;

    if (m_timerActive && m_timerElapsed >= 0x1388)
        m_timerActive = 0;

    return 1;
}

long SEA_SECTOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    return 1;
}

long SEA_SECTOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    long messageType = (long)head.type;

    switch (messageType)
    {
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
        {
            m_renderService->SetGamma(0.05f);

            dword reserved = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;

            if (reserved == 1)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_DEACTIVATE_INTERFACE, m_cameraHandle, m_id, "l",
                                              reserved);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_DEACTIVATE_INTERFACE, m_navigatorHandle, m_id, "l",
                                              reserved);
            }

            m_seaReleasePending = 1;
            GAME_ENTITY *sunLink = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName("sun", 0));

            if (sunLink)
                sunLink->m_owner = (PLAYER *)m_shipData;

            return 0;
        }

        case MSG_SEA_SECTOR_GET_TYPE:
            return (dword) "ship";

        case MSG_NAVIGATOR_SET_SKY_EVENT:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_SET_SKY_EVENT, m_navigatorHandle, m_id, "s",
                                          ((MESSAGE_CURSOR *)pData)->payload.word.firstWord,
                                          &((MESSAGE_CURSOR *)pData)->payload.word.secondWord);
            return 0;

        case MSG_CORE_SPAWN_PLAYER_ENTITY:
        {
            dword shipDataRaw = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            PLAYER *shipData = (PLAYER *)shipDataRaw;

            if (!shipDataRaw)
                return -1;

            if (!strlen(shipData->m_ship.m_model))
                return -1;

            dword shipHandle = m_api->CreateEntityDefault("ship", 4, 0);
            GAME_ENTITY *shipLink = (GAME_ENTITY *)m_api->GetEntity(shipHandle);

            if (shipLink)
            {
                shipLink->m_owner = (PLAYER *)shipDataRaw;
                shipData->m_profile.m_nodeHandle = (int)shipHandle;

                if (!strlen(shipData->m_ship.m_ammoName))
                    strcpy(shipData->m_ship.m_ammoName, "Cannonballs");

                if (shipData->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                {
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_SET_TARGET, m_navigatorHandle, m_id, "l",
                                                  shipHandle);
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CAMERA_FOLLOW_SET_TARGET, m_cameraHandle, m_id, "ll", 0,
                                                  shipHandle);
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_PLANE_SET_CURRENT_SHIP, m_planeHandle, m_id, "l",
                                                  shipHandle);
                }
            }

            return shipHandle;
        }

        case MSG_NAVIGATOR_UPDATE_COMBAT:
        {
            dword eventData[3];
            memcpy(eventData, &((MESSAGE_CURSOR *)pData)->payload.word.secondWord, sizeof(eventData));
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_UPDATE_COMBAT, m_navigatorHandle, m_id, "s",
                                          sizeof(eventData), eventData);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_UPDATE_COMBAT, m_planeHandle, m_id, 0);
            return 0;
        }

        case MSG_SEA_SECTOR_SET_COMBAT_DATA:
        {
            byte eventBuffer[TACTIC_RESULT_MESSAGE_BYTES];
            memcpy(eventBuffer, &((MESSAGE_CURSOR *)pData)->payload.word.secondWord, sizeof(eventBuffer));
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_SEA_SECTOR_SET_COMBAT_DATA, m_navigatorHandle, m_id, "s",
                                          sizeof(eventBuffer), eventBuffer);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_UPDATE_COMBAT, m_planeHandle, m_id, 0);
            return 0;
        }

        case MSG_CORE_SET_PREVIOUS_LOCATION:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CORE_SET_PREVIOUS_LOCATION, m_navigatorHandle, m_id, "s",
                                          ((MESSAGE_CURSOR *)pData)->payload.word.firstWord,
                                          &((MESSAGE_CURSOR *)pData)->payload.word.secondWord);
            return 0;

        case MSG_CORE_LOAD_LOCATION:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_navigatorHandle, m_id, "s",
                                          ((MESSAGE_CURSOR *)pData)->payload.word.firstWord,
                                          &((MESSAGE_CURSOR *)pData)->payload.word.secondWord);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_NAVIGATOR_SET_VIEWPORT, m_navigatorHandle, m_id, "l",
                                          m_viewHandle);
            return 0;
    }

    return 0;
}

long SEA_SECTOR::Realize(dword, long)
{
    return 1;
}
