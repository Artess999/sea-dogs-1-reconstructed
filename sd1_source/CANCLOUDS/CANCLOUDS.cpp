#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "CANCLOUDS.h"
#include "message_cursor.h"

// The texture index the module keeps for its lifetime (0xFFFFFFFF until the
// first load).
static long g_texture = -1;
static dword g_eventData;
static const float s_rand_scale = 0.000030518509f;

__declspec(dllexport) Entity *CreateEntity()
{
    return new CANCLOUDS;
}

dword CANCLOUDS::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    long id = ((VAPI *)m_api)->FindEntityByName("coordinator", "coordinator");
    if (id >= 0)
        m_node = (COORDINATOR_API *)((VAPI *)m_api)->GetEntity(id);

    long texture = g_texture;
    m_flags = 1;
    m_lifetimeBudget = 100;
    m_offsetX = 0.0f;
    m_offsetY = 0.0f;
    m_offsetZ = 0.0f;
    m_directionX = 1.0f;
    m_directionY = 0.0f;
    m_directionZ = 0.0f;
    m_spawnAccumulator = 0.0f;
    unk_A4 = 0.0f;

    if (texture == -1)
        g_texture = m_renderer->LoadTextureResource((dword) "smoke.tf");

    for (long i = 0; i < 20; ++i)
        m_particle[i].flags = 0;
    return 1;
}

long CANCLOUDS::Realize(dword, long)
{

    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_SRCALPHA);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_DITHERENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);

    for (long i = 19; i >= 0; --i)
    {
        CANCLOUDS_PARTICLE *particle = &m_particle[i];

        if (particle->flags)
        {
            long frame = (long)((1.0f - particle->ratio) * 15.0f);

            m_renderer->DrawGridSprite(particle->x + m_offsetX, particle->y + m_offsetY, particle->z + m_offsetZ,
                                       particle->scale, g_texture, 1.0f, 4, 4, frame);
        }
    }

    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ZENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_DITHERENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

dword CANCLOUDS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    CANCLOUDS_HEAD_STORAGE header;
    header.head = ((MESSAGE_CURSOR *)pData)->head;
    CANCLOUDS_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    if (header.head.type == 0x0E)
    {
        m_offsetX = *cursor.floats++;
        m_offsetY = *cursor.floats++;
        m_offsetZ = *cursor.floats++;

        float radius = cursor.floats[0];
        header.fields.angle = cursor.floats[1];

        m_directionX = (float)sin(header.fields.angle) * (float)cos(radius);
        m_directionY = -(float)sin(radius);
        m_directionZ = (float)cos(header.fields.angle) * (float)cos(radius);

        if (m_node)
        {
            float windAngle = m_node->GetFloat(1);
            float windStrength = m_node->GetFloat(0) * 0.08f;

            m_windX = (float)cos(windAngle) * windStrength;
            m_windZ = (float)sin(windAngle) * windStrength;
        }
    }
    return 1;
}

dword CANCLOUDS::Execute(dword delta)
{
    if (!delta)
        return 0;

    float dt = (float)delta * 0.001f;

    if (m_lifetimeBudget > 0)
    {
        float spawnTotal = dt * 100.0f + m_spawnAccumulator;
        long spawnTarget = (long)spawnTotal;
        long spawned = 0;

        m_spawnAccumulator = spawnTotal - (float)spawnTarget;

        for (long i = 0; i < 20; ++i)
        {
            CANCLOUDS_PARTICLE *particle = &m_particle[i];

            if (!particle->flags)
            {
                float speed = (float)fabs((float)rand() * s_rand_scale
                                          / (float)sqrt(m_directionX * m_directionX + m_directionY * m_directionY
                                                        + m_directionZ * m_directionZ))
                                  * 4.5f
                              + 4.0f;

                particle->vx = ((float)(rand() + rand() - 0x7FFE) * s_rand_scale * 0.5f + 0.1f) * m_directionX * speed;
                particle->x = 0.0f;
                particle->y = 0.0f;
                particle->z = 0.0f;

                particle->vy = ((float)(rand() + rand() - 0x7FFE) * s_rand_scale * 0.5f + 0.1f) * m_directionY * speed;
                particle->vz = ((float)(rand() - 0x3FFF) * s_rand_scale + 0.1f) * m_directionZ * speed;

                float lifetime = (float)((rand() - 0x3FFF) * 1000) * s_rand_scale;
                particle->limit = (long)lifetime + 8000;
                particle->counter = 0;
                particle->flags = 0x80000000;
                particle->scale = 0.2f;
                particle->grow =
                    (float)(rand() - 0x3FFF) * s_rand_scale * 0.0005f + (float)fabs(particle->vz) * 0.001f + 0.0008f;
                particle->ratio = 1.0f;

                if (spawned >= spawnTarget)
                    break;
                ++spawned;
            }
        }
    }

    m_lifetimeBudget -= delta;

    long alive = 0;

    for (long i = 19; i >= 0; --i)
    {
        CANCLOUDS_PARTICLE *particle = &m_particle[i];

        if (particle->flags)
        {
            if (particle->flags & 1)
            {
                particle->scale += dt * particle->grow;

                if (fabs(particle->vx) > 0.1f)
                    particle->vx *= 0.7f;
                if (fabs(particle->vy) > 0.1f)
                    particle->vy *= 0.7f;
                if (fabs(particle->vz) > 0.15f)
                    particle->vz *= 0.5f;
            }
            else
            {
                float horizontalDecay = 1.0f - dt * 2.8f;
                if (horizontalDecay < 0.0f)
                    horizontalDecay = 0.0f;
                particle->vx *= horizontalDecay;
                particle->vy *= (horizontalDecay < 0.0f) ? 0.0f : horizontalDecay;

                float verticalDecay = 1.0f - dt * 3.4f;

                if (verticalDecay < 0.0f)
                    verticalDecay = 0.0f;
                particle->vz = verticalDecay * particle->vz * 0.3f;

                if (fabs(particle->vz) < 0.4f)
                    particle->flags |= 1;
            }

            particle->x += (m_windX + particle->vx) * dt * 0.5f;
            particle->y += (particle->vy + 0.06f) * dt * 0.5f;
            particle->z += (m_windZ + particle->vz) * dt * 0.5f;
            particle->counter += delta;
            particle->ratio = 1.0f - (float)particle->counter / particle->limit;

            if (particle->counter < (dword)particle->limit)
                ++alive;
            else
                particle->flags = 0;
        }
    }

    if (alive == 0 && m_lifetimeBudget < 0)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, (char *)&g_eventData);
    return 0;
}
