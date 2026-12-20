#include <windows.h>
#include "engine_views.h"
#include <stdio.h>
#include <string.h>
#include "SEA_SECTOR.h"
#include "message_cursor.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "s", "ll", ...); it is reached through the
// interface's own table, not as a thiscall member.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SEA_SECTOR;
}

SEA_SECTOR::~SEA_SECTOR()
{
    m_api->v37(m_api->v42("alphablender", 0));
    m_api->v37(m_api->v42("explosion_x", 0));
    m_api->v37(m_api->v42("fountain", 0));
    m_api->v37(m_api->v42("fish", 0));
    m_api->v03("ballistic", 0);
    m_api->v03("canclouds", 0);
    m_api->v03("explosion", 0);
}

dword SEA_SECTOR::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_event = (void *)m_api->v60(-1);

    if (!m_event)
        return 0;

    m_renderService = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_renderService)
        return 0;

    m_renderService->SetGamma(0.05f);

    m_secondaryService = (SOUND_API *)m_api->v59(m_api->v50(), 3);

    if (!m_secondaryService)
        return 0;

    m_api->v62(1, m_id, 0);

    long screenData[6];
    m_flags = 1;
    m_api->v29(screenData);

    m_api->v35("alphablender", 0x2D, 0);

    if ((long)m_api->v42("explosion_x", 0) == -1)
        m_api->v35("explosion_x", 0x2D, 0);

    m_cameraHandle = m_api->v35("camera_follow", 0x200, 0);

    screenData[3] = 0;
    screenData[4] = 0;
    screenData[5] = 0;

    VIEW_STATE view;
    view.left = 0;
    view.right = screenData[0];
    view.mode = 0x0D;
    view.top = 0;
    view.bottom = screenData[1];
    view.scale = 1.2f;
    view.handle = m_cameraHandle;
    view.flag = 0xFFFFFFFF;
    m_viewHandle = m_api->v68(&view);

    if ((long)m_api->v35("sea", 0x20, 0) <= 0)
    {
        FILE *errorFile = fopen("errors.err", "a");

        if (errorFile)
        {
            fprintf(errorFile, "sea_id < 0\n");
            fclose(errorFile);
        }
    }

    m_shelfHandle = m_api->v35("shelf", 2, 0);
    m_api->v35("touch", 5, 0);
    m_planeHandle = m_api->v35("plane", 5, 0);

    m_api->v40(m_api->v35("coordinator", 0, 0));

    m_api->v35("sky", 4, 0);

    m_api->v40(m_api->v35("sun", 5, 0));

    m_navigatorHandle = m_api->v35("navigator", 0x100, 0);

    SEA_SECTOR_LINK *navigator = (SEA_SECTOR_LINK *)m_api->v40(m_navigatorHandle);

    if (navigator)
        navigator->m_shipData = m_shipData;

    m_api->v35("squad_control", 0x1FE, 0);
    m_api->v35("fountain", 0x32, 0);
    m_api->v35("fish", 3, 0);

    m_api->v01("ballistic", 0);
    m_api->v01("canclouds", 0);
    m_api->v01("explosion", 0);

    m_seaReleasePending = 1;
    m_timerActive = 1;
    m_timerElapsed = 0;
    m_api->v54((dword)m_api->v50(), 1);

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

dword SEA_SECTOR::Execute(dword delta)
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

dword SEA_SECTOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    return 1;
}

dword SEA_SECTOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    long messageType = (long)head.type;

    switch (messageType)
    {
        case 0x17:
        {
            m_renderService->SetGamma(0.05f);

            dword reserved = ((MESSAGE_CURSOR *)pData)->payload.word.word0;

            if (reserved == 1)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x17, m_cameraHandle, m_id, "l", reserved);
                (VAPI_EVENT_OF(m_api))(m_api, 0x17, m_navigatorHandle, m_id, "l", reserved);
            }

            m_seaReleasePending = 1;
            SEA_SECTOR_LINK *sunLink = (SEA_SECTOR_LINK *)m_api->v40(m_api->v42("sun", 0));

            if (sunLink)
                sunLink->m_shipData = m_shipData;

            return 0;
        }

        case 0x13:
            return (dword) "ship";

        case 0x204:
            (VAPI_EVENT_OF(m_api))(m_api, 0x204, m_navigatorHandle, m_id, "s",
                                   ((MESSAGE_CURSOR *)pData)->payload.word.word0,
                                   &((MESSAGE_CURSOR *)pData)->payload.word.word1);
            return 0;

        case 0x7D1:
        {
            dword shipDataRaw = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
            SEA_SECTOR_SHIP *shipData = (SEA_SECTOR_SHIP *)shipDataRaw;

            if (!shipDataRaw)
                return (dword)-1;

            if (!strlen(shipData->name))
                return (dword)-1;

            dword shipHandle = m_api->v35("ship", 4, 0);
            SEA_SECTOR_LINK *shipLink = (SEA_SECTOR_LINK *)m_api->v40(shipHandle);

            if (shipLink)
            {
                shipLink->m_shipData = shipDataRaw;
                shipData->m_shipHandle = shipHandle;

                if (!strlen(shipData->cargo))
                    strcpy(shipData->cargo, "Cannonballs");

                if (shipData->unk_1C4 == 1)
                {
                    (VAPI_EVENT_OF(m_api))(m_api, 0x7EA, m_navigatorHandle, m_id, "l", shipHandle);
                    (VAPI_EVENT_OF(m_api))(m_api, 0x7EA, m_cameraHandle, m_id, "ll", 0, shipHandle);
                    (VAPI_EVENT_OF(m_api))(m_api, 0x7EA, m_planeHandle, m_id, "l", shipHandle);
                }
            }

            return shipHandle;
        }

        case 0x7D4:
        {
            dword eventData[3];
            memcpy(eventData, &((MESSAGE_CURSOR *)pData)->payload.word.word1, 12);
            (VAPI_EVENT_OF(m_api))(m_api, 0x7D4, m_navigatorHandle, m_id, "s", 0x0C, eventData);
            (VAPI_EVENT_OF(m_api))(m_api, 0x7D4, m_planeHandle, m_id, 0);
            return 0;
        }

        case 0x7D8:
        {
            byte eventBuffer[0x550];
            memcpy(eventBuffer, &((MESSAGE_CURSOR *)pData)->payload.word.word1, 0x550);
            (VAPI_EVENT_OF(m_api))(m_api, 0x7D8, m_navigatorHandle, m_id, "s", 0x550, eventBuffer);
            (VAPI_EVENT_OF(m_api))(m_api, 0x7D4, m_planeHandle, m_id, 0);
            return 0;
        }

        case 0x7D9:
            (VAPI_EVENT_OF(m_api))(m_api, 0x7D9, m_navigatorHandle, m_id, "s",
                                   ((MESSAGE_CURSOR *)pData)->payload.word.word0,
                                   &((MESSAGE_CURSOR *)pData)->payload.word.word1);
            return 0;

        case 0xBB8:
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_navigatorHandle, m_id, "s",
                                   ((MESSAGE_CURSOR *)pData)->payload.word.word0,
                                   &((MESSAGE_CURSOR *)pData)->payload.word.word1);
            (VAPI_EVENT_OF(m_api))(m_api, 0x13, m_navigatorHandle, m_id, "l", m_viewHandle);
            return 0;
    }

    return 0;
}

dword SEA_SECTOR::Realize(dword, dword)
{
    return 1;
}
