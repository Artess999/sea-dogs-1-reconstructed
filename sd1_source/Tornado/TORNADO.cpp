#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"
#include "message_cursor.h"

// Tornado.dll: derived entity, export and subsystem orchestration.

static long g_tornadoTex = -1;
static long g_smokeTex = -1;

__declspec(dllexport) Entity *CreateEntity()
{
    return new TORNADO;
}

TORNADO::TORNADO()
{
}

TORNADO::~TORNADO()
{
}

dword TORNADO::Init(void *api)
{
    srand(GetTickCount() ^ (unsigned int)this);

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_coordinator = (COORDINATOR_API *)m_api->GetEntity(m_api->FindEntityByName("coordinator", "coordinator"));
    if (!m_coordinator)
        return 0;

    if (g_tornadoTex == -1)
        g_tornadoTex = m_renderer->LoadTextureResource((dword) "tornado.tf");

    if (g_smokeTex == -1)
        g_smokeTex = m_renderer->LoadTextureResource((dword) "smoke.tf");

    m_smoke = new TORNADO_SMOKE(g_tornadoTex);
    ResetWind();

    m_accumMs = 0;

    float pos[3];
    m_coordinator->GetVec3(3, (CVECTOR *)pos);
    m_value[0] = pos[0];
    m_value[1] = pos[1];
    m_value[2] = pos[2];
    m_flags = 0x11;

    return 1;
}

void TORNADO::ResetWind()
{
    float angle = (float)rand() * 0.00019175345f;
    float speed = (float)rand() * 0.000018311106f + 0.4f;

    m_windX = (float)sin(angle) * speed;
    m_windZ = (float)cos(angle) * speed;
    m_windTimer = (float)(rand() & 0xFF) + 100.0f;
}

dword TORNADO::ProcessMessage(LPBYTE pData)
{
    if (((MESSAGE_CURSOR *)pData)->head.type == 0x0E)
    {
        float pos[3];
        m_coordinator->GetVec3(4, (CVECTOR *)pos);
        TORNADO_SMOKE *smoke = m_smoke;
        smoke->m_ringPhase = pos[0];
        smoke->m_radialPhase = pos[1];
        smoke->m_brightnessPhase = pos[2];
    }
    return 0;
}

dword TORNADO::Execute(dword delta)
{
    float dt = (float)delta * 0.001f;

    m_windTimer -= dt;
    if (m_windTimer < 0.0f)
        ResetWind();

    m_value[0] += dt * m_windX;
    m_value[2] += dt * m_windZ;

    m_smoke->Update(dt);

    float emitterX = m_smoke->m_offsetX + m_value[0];
    float emitterZ = m_smoke->m_offsetZ + m_value[2];
    m_particles.Update(dt, emitterX, emitterZ);

    m_accumMs += delta;
    if (m_accumMs > 500)
    {
        m_accumMs -= 500;
        for (dword id = m_api->FindEntityByName("ship", 0); (long)id > 0; id = m_api->SelectNextEntity())
        {
            TORNADO_SHIP *ship = (TORNADO_SHIP *)m_api->GetEntity(id);
            if (!ship)
                continue;

            float smokeZ = m_smoke->m_offsetZ;
            float deltaZ = ship->z - smokeZ - m_value[2];
            float smokeX = m_smoke->m_offsetX;
            float deltaX = ship->x - smokeX - m_value[0];
            float distanceSquared = deltaZ * deltaZ + deltaX * deltaX;
            float radius = (ship->m_boundsAX + ship->m_boundsAZ) * 0.5f;

            if (distanceSquared < (radius + 40.0f) * (radius + 40.0f))
            {
                float factor = 1.0f;
                if (distanceSquared > (radius + 1.0f) * (radius + 1.0f))
                    factor = 1.0f - ((float)sqrt(distanceSquared) - 1.0f - radius) * 0.025641026f;
                double attenuation = pow(factor, 2.0);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x100, id, 0, "f", attenuation);
            }
        }
    }

    float coordX = m_value[0];
    float coordY = m_value[1];
    float coordZ = m_value[2];
    float pos[3] = {coordX, coordY, coordZ};
    m_coordinator->SetVec3(3, (const CVECTOR *)pos);
    m_coordinator->SetVec3(4, (const CVECTOR *)pos);

    return 0;
}

long TORNADO::Realize(dword, long)
{

    m_renderer->ApplyTransform((dword)m_matrix);
    m_renderer->SetRenderState(0x16, 1);
    m_renderer->SetRenderState(0x0E, 0);
    m_renderer->SetRenderState(0x1B, 1);
    m_renderer->SetRenderState(0x13, 2);
    m_renderer->SetRenderState(0x14, 2);
    m_renderer->DrawMesh((dword)&m_smoke->m_mesh);
    m_renderer->DrawSpriteQuads(0, (dword)g_smokeTex, 4, 4, m_particles.m_vertexCount, (dword)m_particles.m_vertices);
    m_renderer->SetRenderState(0x1B, 0);
    m_renderer->SetRenderState(0x16, 3);
    m_renderer->SetRenderState(0x0E, 1);

    return 0;
}
