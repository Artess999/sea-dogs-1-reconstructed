#include <windows.h>
#include "api2d.h"
#include "WSPOPUP.h"

static char g_wspopup2Name[] = "wspopup2";
static char g_wspopup2Class[] = "wspopup";

dword WSPOPUP2::Init(void *api)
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

    InitResources();

    long existingId = (long)m_api->FindEntityByName(g_wspopup2Class, g_wspopup2Name);
    if (existingId != (long)m_id)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, existingId, 0);

    if (existingId > 0)
    {
        while (1)
        {
            long nextId = (long)m_api->SelectNextEntity();
            if (nextId <= 0)
                break;
            if (nextId != (long)m_id)
                (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, nextId, 0);
        }
    }

    return 1;
}
