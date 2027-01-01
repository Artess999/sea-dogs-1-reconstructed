#include <windows.h>
#include "log.h"
#include <math.h>
#include "message_cursor.h"
#include "smoke.h"

static const char s_processMessageName[] = "CSmokeContainer::ProcessMessage(LPBYTE data)";
LOG *g_log = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CSmokeContainer;
}

#pragma optimize("w", on)

BOOL CSmokeContainer::Init(void *_API)
{
    VAPI *api = (VAPI *)_API;
    g_log = (LOG *)api->GetLog();
    m_api = api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    SOUND_API *sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    g_soundService = sound;
    m_coord = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", "coordinator"));
    m_flags = 0x11;
    return 1;
}

#pragma optimize("", on)

long CSmokeContainer::ProcessMessage(LPBYTE data)
{
    int durationMs;
    long flags;
    float fireDepth;
    float worldX;
    float worldY;
    float localZ;
    float fireWidth;
    try
    {
        if (!data)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)data)->head;
        data += sizeof(MESSAGE_HEAD);
        if (head.type == MSG_ENGINE_SET_DATA)
        {
            durationMs = *reinterpret_cast<dword *>(data);
            data += sizeof(dword);
            flags = *reinterpret_cast<long *>(data);
            data += sizeof(long);
            worldX = *reinterpret_cast<float *>(data);
            data += sizeof(float);
            worldY = *reinterpret_cast<float *>(data);
            data += sizeof(float);
            localZ = *reinterpret_cast<float *>(data);
            data += sizeof(float);
            fireWidth = *reinterpret_cast<float *>(data);
            data += sizeof(float);
            fireDepth = *reinterpret_cast<float *>(data);
            data += sizeof(float);

            unsigned int spawnIndex;
            unsigned int clearIndex = 0;
            if (!(flags & 0x80))
            {
                for (spawnIndex = 0; spawnIndex < (int)(SMOKE_CONTAINER_CAPACITY); ++spawnIndex)
                {
                    if (!m_smoke[spawnIndex].IsActive())
                    {
                        m_smoke[spawnIndex].Init(worldX, worldY, localZ, durationMs, m_matrix.m, flags, flags >> 16,
                                                 fireWidth, fireDepth);
                        return 1;
                    }
                }
            }
            else
            {
                for (; clearIndex < (int)(SMOKE_CONTAINER_CAPACITY); ++clearIndex)
                {
                    m_smoke[clearIndex].Kill();
                }
            }
        }
        return 0;
    }
    catch (char *errorMessage)
    {
        g_log->AppendTrace(errorMessage);
        g_log->AppendTrace((void *)s_processMessageName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)s_processMessageName);
        throw;
    }
}

long CSmokeContainer::Realize(dword delta, long viewIndex)
{

    for (int smokeIndex = 0; smokeIndex < (int)(SMOKE_CONTAINER_CAPACITY); ++smokeIndex)
    {
        if (m_smoke[smokeIndex].m_active)
            m_smoke[smokeIndex].Draw(m_service);
    }
    return 0;
}

long CSmokeContainer::Execute(dword delta)
{
    float angle = m_coord->GetFloat(1);
    float radius = m_coord->GetFloat(0) * 0.2f;

    for (int smokeIndex = 0; smokeIndex < (int)(SMOKE_CONTAINER_CAPACITY); ++smokeIndex)
    {
        if (m_smoke[smokeIndex].m_active)
        {
            m_smoke[smokeIndex].Transform(m_matrix.m);
            m_smoke[smokeIndex].Update(delta, angle, radius);
        }
    }
    return 0;
}
