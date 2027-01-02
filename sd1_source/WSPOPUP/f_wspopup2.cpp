#include <windows.h>
#include "api2d.h"
#include "WSPOPUP.h"

BOOL WSPOPUP2::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (!m_api2d)
        return 0;

    if (!InitResources())
    {
        return 0;
    }

    long existingId = (long)m_api->FindEntityByName("wspopup", "wspopup2");
    if (existingId != (long)m_id)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, existingId, 0);

    if (existingId > 0)
    {
        while (1)
        {
            long nextId = (long)m_api->SelectNextEntity();
            if (nextId <= 0)
                break;
            if (nextId != (long)m_id)
                (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, nextId, 0);
        }
    }

    return 1;
}
