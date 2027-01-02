#include <windows.h>
#include "cvector.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(&m_pos, 0, sizeof(m_pos) + sizeof(m_dir));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_VECTOR_COMPONENT_COUNT)
    {
        return 0;
    }
    m_pos.v[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE;
}

BOOL FIRE::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_handle = m_service->LoadTextureResource((dword) "fire.tf");
    m_flags = 0x11;
    if (m_handle == -1)
        return 0;

    m_timer = 0x2710;
    m_spawnFraction = 0.0f;

    for (dword i = 0; i < (int)(FIRE_PARTICLE_COUNT); ++i)
    {
        m_particles[i].lifetime = 1;
        m_particles[i].age = 2;
        m_particles[i].lifeRatio = 2.0f;
    }
    return 1;
}

long FIRE::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        MESSAGE_PAYLOAD_CURSOR cursor;
        cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

        m_refId = cursor.PeekWord();
        cursor.SkipWords(1);
        if (m_refId == -1)
            m_timer = -1;

        m_pos.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.z = cursor.PeekFloat();

        GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_refId);
        if (node)
        {
            float cy = (float)cos(node->m_angles.y);
            float sy = (float)sin(node->m_angles.y);
            float cx = (float)cos(node->m_angles.x);
            float sx = (float)sin(node->m_angles.x);
            float cz = (float)cos(node->m_angles.z);
            float sz = (float)sin(node->m_angles.z);

            float dx = m_pos.x - node->m_matrix.m30;
            float dy = m_pos.y - node->m_matrix.m31;
            float dz = m_pos.z - node->m_matrix.m32;

            m_pos.x = (sz * sx * cy - cz * sy) * dz + (sz * sx * sy + cz * cy) * dx + (sz * cx) * dy;
            m_pos.y = (cz * sx * cy + sz * sy) * dz + (cz * sx * sy - sz * cy) * dx + (cz * cx) * dy;
            m_pos.z = (cx * cy) * dz + (cx * sy) * dx + (-sx) * dy;
        }

        m_dir.x = 0.0f;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;
    }

    return 1;
}

long FIRE::Realize(dword, long)
{
    CVECTOR pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    float transformOut[3] = {0.0f, 0.0f, 0.0f};

    m_service->UpdateCamera((const ENGINE_FLOAT3 *)&pos, (const ENGINE_FLOAT3 *)transformOut);

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE *particle = &m_particles[i];

        if (particle->lifeRatio < 1.0f)
        {
            int frameIndex = (int)(particle->lifeRatio * 12.0f);

            m_service->DrawGridSprite(particle->pos.x, particle->pos.y, particle->pos.z, 0.07f, m_handle, 1.0f, 4, 4,
                                      frameIndex);
        }
    }

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long FIRE::Execute(dword delta)
{
    float step = (float)delta * 0.001f;
    CVECTOR pos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
    CVECTOR transformOut = CVECTOR(0.0f, 0.0f, 0.0f);

    m_service->UpdateCamera((const ENGINE_FLOAT3 *)&pos, (const ENGINE_FLOAT3 *)&transformOut);

    m_timer -= (long)delta;
    if (m_timer > 0)
    {
        float spawnAcc = (float)(rand() - 0x3FFF) * 0.00015259255f + step * 8.0f + m_spawnFraction;
        long spawnCount = (long)spawnAcc;

        m_spawnFraction = spawnAcc - (float)spawnCount;

        for (long i = 0; i < spawnCount; ++i)
        {
            for (long slot = 0; slot < (int)(FIRE_PARTICLE_COUNT); ++slot)
            {
                if (m_particles[slot].lifeRatio >= 1.0f)
                {
                    m_particles[slot].pos.x = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_matrix.m30;
                    m_particles[slot].pos.y = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_matrix.m31;
                    m_particles[slot].pos.z = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_matrix.m32;

                    float scale = 0.1f / (float)sqrt(m_dir.x * m_dir.x + m_dir.y * m_dir.y + m_dir.z * m_dir.z);

                    m_particles[slot].velocity.x = scale * m_dir.x + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;
                    m_particles[slot].velocity.y = scale * m_dir.y + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;
                    m_particles[slot].velocity.z = scale * m_dir.z + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;

                    float spread = (float)((rand() - 0x3FFF) * 700) * -3.0518509e-05f;
                    long lifetime = 0x9C4 - (long)spread;
                    m_particles[slot].lifetime = (dword)lifetime;
                    m_particles[slot].age = 0;
                    m_particles[slot].lifeRatio = 0.0f;
                    break;
                }
            }
        }
    }

    long aliveCount = 0;
    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE *particle = &m_particles[i];

        if (particle->lifeRatio >= 1.0f)
            continue;

        float *vel = particle->velocity.v;
        particle->pos.x += *vel++ * step;
        particle->pos.y += *vel++ * step;
        particle->pos.z += *vel++ * step;
        particle->age += delta;
        particle->lifeRatio = (float)particle->age / particle->lifetime;

        if (particle->lifeRatio < 1.0)
            ++aliveCount;
    }

    if (aliveCount == 0 && m_timer < 0)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (word)m_id, 0);

    return 1;
}
