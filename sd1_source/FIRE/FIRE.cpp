#include <windows.h>
#include "vec3.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE.h"
#include "message_cursor.h"

struct FIRE_VEC3
{
    float x, y, z;

    FIRE_VEC3()
    {
    }

    FIRE_VEC3(float value) : x(value), y(value), z(value)
    {
    }

    FIRE_VEC3(float px, float py, float pz) : x(px), y(py), z(pz)
    {
    }
};

FIRE_BASE::FIRE_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FIRE_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FIRE_BASE::Execute(dword delta)
{
    return 0;
}

dword FIRE_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FIRE_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_pos.bits[0] = value0;
    m_pos.bits[1] = value1;
    m_pos.bits[2] = value2;
    m_dir.bits[0] = value3;
    m_dir.bits[1] = value4;
    m_dir.bits[2] = value5;
    return 1;
}

dword FIRE_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

long FIRE_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE;
}

dword FIRE::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    if (m_handle == -1)
        return 0;

    m_timer = 0x2710;
    m_spawnFraction = 0.0f;

    for (dword i = 0; i < 50; ++i)
    {
        m_particles[i].lifetime = 1;
        m_particles[i].age = 2;
        m_particles[i].lifeRatio = 2.0f;
    }
    return 1;
}

dword FIRE::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        FIRE_MESSAGE_CURSOR cursor;
        cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;

        m_ownerId = *cursor.words++;
        if (m_ownerId == (dword)-1)
            m_timer = -1;

        m_pos.x = *cursor.floats++;
        m_pos.y = *cursor.floats++;
        m_pos.z = *cursor.floats;

        FIRE_NODE *node = (FIRE_NODE *)((VAPI *)m_api)->GetEntity(m_ownerId);
        if (node)
        {
            float cy = (float)cos(node->angleY);
            float sy = (float)sin(node->angleY);
            float cx = (float)cos(node->angleX);
            float sx = (float)sin(node->angleX);
            float cz = (float)cos(node->angleZ);
            float sz = (float)sin(node->angleZ);

            float dx = m_pos.x - node->posX;
            float dy = m_pos.y - node->posY;
            float dz = m_pos.z - node->posZ;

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
    VEC3_UNION pos;
    pos.bits[0] = m_pos.bits[0];
    pos.bits[1] = m_pos.bits[1];
    pos.bits[2] = m_pos.bits[2];
    float transformOut[3] = {0.0f, 0.0f, 0.0f};

    m_service->UpdateCamera((const ENGINE_FLOAT3 *)&pos, (const ENGINE_FLOAT3 *)transformOut);

    m_service->SetRenderState(0x1B, 1);
    m_service->SetRenderState(0x13, 0x0A);
    m_service->SetRenderState(0x14, 2);
    m_service->SetRenderState(0x0E, 0);

    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE *p = &m_particles[i];

        if (p->lifeRatio < 1.0f)
        {
            int frameIndex = (int)(p->lifeRatio * 12.0f);

            m_service->DrawGridSprite(p->pos.x, p->pos.y, p->pos.z, 0.07f, m_handle, 1.0f, 4, 4, frameIndex);
        }
    }

    m_service->SetRenderState(0x0E, 1);
    m_service->SetRenderState(0x1B, 0);
    return 1;
}

dword FIRE::Execute(dword delta)
{
    float step = (float)delta * 0.001f;
    FIRE_VEC3 pos = FIRE_VEC3(m_pos.x, m_pos.y, m_pos.z);
    FIRE_VEC3 transformOut = FIRE_VEC3(0.0f);

    m_service->UpdateCamera((const ENGINE_FLOAT3 *)&pos, (const ENGINE_FLOAT3 *)&transformOut);

    m_timer -= (long)delta;
    if (m_timer > 0)
    {
        float spawnAcc = (float)(rand() - 0x3FFF) * 0.00015259255f + step * 8.0f + m_spawnFraction;
        long spawnCount = (long)spawnAcc;

        m_spawnFraction = spawnAcc - (float)spawnCount;

        for (long i = 0; i < spawnCount; ++i)
        {
            for (long slot = 0; slot < 50; ++slot)
            {
                if (m_particles[slot].lifeRatio >= 1.0f)
                {
                    m_particles[slot].pos.x = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_origin[0];
                    m_particles[slot].pos.y = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_origin[1];
                    m_particles[slot].pos.z = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_origin[2];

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
        FIRE_PARTICLE *p = &m_particles[i];

        if (p->lifeRatio >= 1.0f)
            continue;

        p->pos.x += p->velocity.x * step;
        p->pos.y += p->velocity.y * step;
        p->pos.z += p->velocity.z * step;
        p->age += delta;
        p->lifeRatio = (float)p->age / p->lifetime;

        if (p->lifeRatio < 1.0)
            ++aliveCount;
    }

    if (aliveCount == 0 && m_timer < 0)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);

    return 1;
}
