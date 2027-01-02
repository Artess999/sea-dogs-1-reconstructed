#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"
#include "message_cursor.h"

static long g_tornadoTex = INVALID_TEXTURE;
static long g_smokeTex = INVALID_TEXTURE;

__declspec(dllexport) Entity *CreateEntity()
{
    return new TORNADO;
}

TORNADO::TORNADO()
{
    m_api = 0;
    m_renderer = 0;
    m_soundService = 0;
    m_coordinator = 0;
    m_smoke = 0;
}

TORNADO::~TORNADO()
{
    if (m_smoke)
    {
        delete m_smoke;
    }
    m_smoke = 0;
}

BOOL TORNADO::Init(void *api)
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

    m_coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", "coordinator"));
    if (!m_coordinator)
        return 0;

    if (g_tornadoTex == INVALID_TEXTURE)
        g_tornadoTex = m_renderer->LoadTextureResource((dword) "tornado.tf");

    if (g_smokeTex == INVALID_TEXTURE)
        g_smokeTex = m_renderer->LoadTextureResource((dword) "smoke.tf");

    if (m_smoke)
    {
        delete m_smoke;
    }
    m_smoke = new TORNADO_SMOKE(g_tornadoTex);
    if (!m_smoke)
    {
        return 0;
    }
    ResetWind();

    m_accumMs = 0;

    CVECTOR pos;
    m_coordinator->GetVec3(3, &pos);
    m_value[0] = pos.x;
    m_value[1] = pos.y;
    m_value[2] = pos.z;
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

long TORNADO::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }
    if (!m_coordinator || !m_smoke)
    {
        return 0;
    }

    if (((MESSAGE_CURSOR *)pData)->head.type == MSG_ENGINE_SET_DATA)
    {
        CVECTOR pos;
        m_coordinator->GetVec3(4, &pos);
        TORNADO_SMOKE *smoke = m_smoke;
        smoke->m_ringPhase = pos.x;
        smoke->m_radialPhase = pos.y;
        smoke->m_brightnessPhase = pos.z;
    }
    return 0;
}

long TORNADO::Execute(dword delta)
{
    if (!m_smoke || !m_coordinator)
    {
        return 0;
    }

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
            GAME_ENTITY *ship = (GAME_ENTITY *)m_api->GetEntity(id);
            if (!ship)
                continue;

            float smokeZ = m_smoke->m_offsetZ;
            float deltaZ = ship->m_pos.z - smokeZ - m_value[2];
            float smokeX = m_smoke->m_offsetX;
            float deltaX = ship->m_pos.x - smokeX - m_value[0];
            float distanceSquared = deltaZ * deltaZ + deltaX * deltaX;
            float radius = (ship->m_boundsB.x + ship->m_boundsB.z) * 0.5f;

            if (distanceSquared < (radius + 40.0f) * (radius + 40.0f))
            {
                float factor = 1.0f;
                if (distanceSquared > (radius + 1.0f) * (radius + 1.0f))
                    factor = 1.0f - ((float)sqrt(distanceSquared) - 1.0f - radius) * 0.025641026f;
                double attenuation = pow(factor, 2.0);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_SHIP_STORM_DAMAGE, id, 0, "f", attenuation);
            }
        }
    }

    float coordX = m_value[0];
    float coordY = m_value[1];
    float coordZ = m_value[2];
    CVECTOR pos(coordX, coordY, coordZ);
    m_coordinator->SetVec3(3, &pos);
    m_coordinator->SetVec3(4, &pos);

    return 0;
}

long TORNADO::Realize(dword, long)
{
    if (!m_renderer || !m_smoke)
    {
        return 0;
    }

    m_renderer->ApplyTransform((dword)&m_matrix);
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->DrawMesh((dword)&m_smoke->m_mesh);
    m_renderer->DrawSpriteQuads(0, (dword)g_smokeTex, 4, 4, m_particles.m_vertexCount, (dword)m_particles.m_vertices);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);

    return 0;
}
