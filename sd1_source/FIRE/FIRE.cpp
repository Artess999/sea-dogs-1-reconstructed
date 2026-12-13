#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FIRE.h"

FIRE_BASE::FIRE_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIRE_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIRE_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIRE_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    float * values = (float *)&m_pos;

    *(dword *)&values[0] = a;
    *(dword *)&values[1] = b;
    *(dword *)&values[2] = c;
    *(dword *)&values[3] = d;
    *(dword *)&values[4] = e;
    *(dword *)&values[5] = f;
    return 1;
}

dword FIRE_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FIRE_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIRE;
}

dword FIRE::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)api)->v50(2));
    if (!m_service)
        return 0;

    m_flags = 0x11;
    if (m_handle == -1)
        return 0;

    m_timer = 0x2710;
    m_16C = 0.0f;

    for (dword i = 0; i < 50; ++i)
    {
        m_particles[i].limit = 1;
        m_particles[i].counter = 2;
        m_particles[i].ratio = 2.0f;
    }
    return 1;
}

dword FIRE::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        dword * values = (dword *)&message->reserved;

        m_20 = *values++;
        if (m_20 == (dword)-1)
            m_timer = -1;

        m_pos.x = *(float *)values++;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values;

        FIRE_NODE * node = (FIRE_NODE *)((VAPI *)m_api)->v40(m_20);
        if (node)
        {
            float cy = (float)cos(node->ay);
            float sy = (float)sin(node->ay);
            float cx = (float)cos(node->ax);
            float sx = (float)sin(node->ax);
            float cz = (float)cos(node->az);
            float sz = (float)sin(node->az);

            float dx = m_pos.x - node->x;
            float dy = m_pos.y - node->y;
            float dz = m_pos.z - node->z;

            m_pos.x = (sz * sx * cy - cz * sy) * dz + (sz * sx * sy + cz * cy) * dx + sz * cx * dy;
            m_pos.y = (cz * sx * cy + sz * sy) * dz + (cz * sx * sy - sz * cy) * dx + cz * cx * dy;
            m_pos.z = cx * cy * dz + cx * sy * dx + (-sx) * dy;
        }
    }

    m_dir.x = 0.0f;
    m_dir.y = 1.0f;
    m_dir.z = 0.0f;
    return 1;
}

dword FIRE::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    float px = m_pos.x;
    float py = m_pos.y;
    float pz = m_pos.z;
    dword out[3] = { 0, 0, 0 };
    FIRE_VEC3 pos;

    pos.x = px;
    pos.y = py;
    pos.z = pz;

    m_service->v36(&pos, out);

    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 0x0A);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE * p = &m_particles[i];

        if (p->ratio < 1.0f)
        {
            int n = (int)(p->ratio * 12.0f);

            m_service->v11(p->pos.x, p->pos.y, p->pos.z, 0.07f, m_handle, 1.0f, 4, 4, n);
        }
    }

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}

dword FIRE::Realize(dword delta)
{
    float step = (float)delta * 0.001f;
    float px = m_pos.x;
    float py = m_pos.y;
    float pz = m_pos.z;
    dword out[3] = { 0, 0, 0 };
    FIRE_VEC3 pos;

    pos.x = px;
    pos.y = py;
    pos.z = pz;

    m_service->v36(&pos, out);

    m_timer -= (long)delta;
    if (m_timer > 0)
    {
        float acc = (float)(rand() - 0x3FFF) * 0.000153f + step * 8.0f + m_16C;
        long count = (long)acc;

        m_16C = acc - (float)count;

        for (long i = 0; i < count; ++i)
        {
            long slot;

            for (slot = 0; slot < 50; ++slot)
            {
                if (m_particles[slot].ratio >= 1.0f)
                    break;
            }

            if (slot < 50)
            {
            m_particles[slot].pos.x = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_B4[0];
            m_particles[slot].pos.y = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_B4[1];
            m_particles[slot].pos.z = (float)(rand() - 0x3FFF) * 9.155552902484487e-07f + m_B4[2];

            float scale = 0.1f / (float)sqrt(m_dir.x * m_dir.x + m_dir.y * m_dir.y +
                                             m_dir.z * m_dir.z);

            m_particles[slot].vel.x = scale * m_dir.x + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;
            m_particles[slot].vel.y = scale * m_dir.y + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;
            m_particles[slot].vel.z = scale * m_dir.z + (float)(rand() - 0x3FFF) * 9.155552902484487e-07f;

            m_particles[slot].limit = (dword)(0x9C4 - (long)((float)((rand() - 0x3FFF) * 700) *
                                                             -3.0517582e-05f));
            m_particles[slot].counter = 0;
            m_particles[slot].ratio = 0.0f;
            }
        }
    }

    long alive = 0;
    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE * p = &m_particles[i];

        if (p->ratio >= 1.0)
            continue;

        p->pos.x += p->vel.x * step;
        p->pos.y += p->vel.y * step;
        p->pos.z += p->vel.z * step;
        p->counter += delta;
        p->ratio = (float)p->counter / p->limit;

        if (p->ratio < 1.0)
            ++alive;
    }

    if (alive == 0 && m_timer < 0)
        (API_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);

    return 1;
}
