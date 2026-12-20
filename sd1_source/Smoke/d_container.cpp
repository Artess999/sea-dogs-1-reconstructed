#include <windows.h>
#include "log.h"
#include <math.h>
#include "smoke.h"

static const char s_processMessageName[] = "CSmokeContainer::ProcessMessage(LPBYTE data)";

LOG *g_log = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CSmokeContainer;
}

dword CSmokeContainer::Init(void *api)
{
    g_log = (LOG *)((VAPI *)api)->GetLog();
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(((VAPI *)api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    g_soundService = (SOUND_API *)m_api->GetService(((VAPI *)api)->GetLayerId(), 3);
    dword coordinatorHandle = m_api->FindEntityByName("coordinator", "coordinator");
    m_coord = (COORDINATOR_API *)m_api->GetEntity(coordinatorHandle);
    m_flags = 0x11;
    return 1;
}

dword CSmokeContainer::ProcessMessage(LPBYTE data)
{
    try
    {
        if (!data)
            return 0;

        SMOKE_MESSAGE_0E *smokeMessage = (SMOKE_MESSAGE_0E *)data;
        MESSAGE_HEAD head = smokeMessage->head;
        if (head.type == 0x0E)
        {
            SMOKE_FIELD *cursor = smokeMessage->fields;
            dword duration = (cursor++)->u;
            long flags = (cursor++)->s;
            float x = (cursor++)->f;
            float y = (cursor++)->f;
            float z = (cursor++)->f;
            float width = (cursor++)->f;
            float depth = (cursor++)->f;

            if (!(flags & 0x80))
            {
                for (unsigned int smokeIndex = 0; smokeIndex < 32; ++smokeIndex)
                {
                    if (!m_smoke[smokeIndex].m_active)
                    {
                        CSmoke *smoke = &m_smoke[smokeIndex];
                        smoke->Init(x, y, z, (int)duration, m_matrix, flags, flags >> 16, width, depth);
                        return 1;
                    }
                }
            }
            else
            {
                for (unsigned int smokeIndex = 0; smokeIndex < 32; ++smokeIndex)
                {
                    CSmoke *smoke = &m_smoke[smokeIndex];
                    smoke->m_active = 0;
                    smoke->m_fire.Reset();
                }
            }
        }
    }
    catch (char *errorMessage)
    {
        g_log->AppendTrace(errorMessage);
        g_log->AppendTrace((void *)s_processMessageName);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)s_processMessageName);
        throw;
    }
    return 0;
}

dword CSmokeContainer::Realize(dword delta, dword viewIndex)
{

    for (int smokeIndex = 0; smokeIndex < 32; ++smokeIndex)
    {
        if (m_smoke[smokeIndex].m_active)
            m_smoke[smokeIndex].Draw(m_service);
    }
    return 0;
}

dword CSmokeContainer::Execute(dword delta)
{
    float angle = m_coord->GetFloat(1);
    float radius = m_coord->GetFloat(0) * 0.2f;

    for (int smokeIndex = 0; smokeIndex < 32; ++smokeIndex)
    {
        if (m_smoke[smokeIndex].m_active)
        {
            m_smoke[smokeIndex].Transform(m_matrix);
            m_smoke[smokeIndex].Update(delta, angle, radius);
        }
    }
    return 0;
}
