#include <windows.h>
#include "api2d.h"
#include "WSPOPUP.h"

static char g_wspopup2Name[] = "wspopup2";
static char g_wspopup2Class[] = "wspopup";

dword WSPOPUP2::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_api2d = (API2D *)m_api->v59(m_api->v50(), 1);
    if (!m_api2d)
        return 0;

    InitResources();

    long v9 = (long)m_api->v42(g_wspopup2Class, g_wspopup2Name);
    if (v9 != (long)m_id)
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, v9, 0);

    if (v9 > 0)
    {
        while (1)
        {
            long v10 = (long)m_api->v43();
            if (v10 <= 0)
                break;
            if (v10 != (long)m_id)
                (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, v10, 0);
        }
    }

    return 1;
}
