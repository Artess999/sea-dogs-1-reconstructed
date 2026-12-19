#include <windows.h>
#include "log.h"
#include <math.h>
#include "smoke.h"

static const char s_processMessageName[] =
    "CSmokeContainer::ProcessMessage(LPBYTE data)";

LOG * g_log = 0;

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new CSmokeContainer;
}

dword CSmokeContainer::Init(void * api)
{
    g_log = (LOG *)((VAPI *)api)->v12();
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SMOKE_SERVICE *)m_api->v59(((VAPI *)api)->v50(), 2);
    if (!m_service)
        return 0;

    g_service3 = (SMOKE_SERVICE *)m_api->v59(((VAPI *)api)->v50(), 3);
    dword handle = m_api->v42("coordinator", "coordinator");
    m_coord = (SMOKE_COORD *)m_api->v40(handle);
    m_flags = 0x11;
    return 1;
}

dword CSmokeContainer::ProcessMessage(MESSAGE * message)
{
    try
    {
        if (!message)
            return 0;

        SMOKE_MESSAGE_0E * msg = (SMOKE_MESSAGE_0E *)message;
        MESSAGE_HEAD head = msg->head;
        if (head.type == 0x0E)
        {
            SMOKE_FIELD * data = msg->fields;
            dword duration = (data++)->u;
            long flags = (data++)->s;
            float x = (data++)->f;
            float y = (data++)->f;
            float z = (data++)->f;
            float a = (data++)->f;
            float b = (data++)->f;

            if (!(flags & 0x80))
            {
                for (unsigned int i = 0; i < 32; ++i)
                {
                    if (!m_smoke[i].m_active)
                    {
                        CSmoke * smoke = &m_smoke[i];
                        smoke->Init(x, y, z, (int)duration, m_matrix,
                                    flags, flags >> 16, a, b);
                        return 1;
                    }
                }
            }
            else
            {
                for (unsigned int i = 0; i < 32; ++i)
                {
                    CSmoke * smoke = &m_smoke[i];
                    smoke->m_active = 0;
                    smoke->m_fire.Reset();
                }
            }
        }
    }
    catch (char * e)
    {
        g_log->v01(e);
        g_log->v01((void *)s_processMessageName);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)s_processMessageName);
        throw;
    }
    return 0;
}

dword CSmokeContainer::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    for (int i = 0; i < 32; ++i)
    {
        if (m_smoke[i].m_active)
            m_smoke[i].Draw(m_service);
    }
    return 0;
}

dword CSmokeContainer::Realize(dword delta)
{
    float angle = m_coord->v11(1);
    float radius = m_coord->v11(0) * 0.2f;

    for (int i = 0; i < 32; ++i)
    {
        if (m_smoke[i].m_active)
        {
            m_smoke[i].Transform(m_matrix);
            m_smoke[i].Update(delta, angle, radius);
        }
    }
    return 0;
}
