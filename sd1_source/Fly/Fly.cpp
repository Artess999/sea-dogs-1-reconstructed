#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "Fly.h"

FLY_BASE::FLY_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FLY_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FLY_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FLY_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FLY_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    float * values = (float *)m_pos;

    *(dword *)&values[0] = a;
    *(dword *)&values[1] = b;
    *(dword *)&values[2] = c;
    *(dword *)&values[3] = d;
    *(dword *)&values[4] = e;
    *(dword *)&values[5] = f;
    return 1;
}

dword FLY_BASE::SetValue(dword index, float value)
{
    m_pos[index] = value;
    return 1;
}

dword FLY_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FLY;
}

dword FLY::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_service)
        return 0;

    m_node = (FLY_NODE *)m_api->v75(0);
    if (!m_node)
        return 0;

    m_particles_api = (SERVICE *)m_api->v59(m_api->v50(3));
    if (!m_particles_api)
        return 0;

    m_flags = 0x11;
    m_texture = m_service->v06("fly.tf");
    if (m_texture == -1)
        return 0;

    m_count = 0;
    m_158 = 1;
    m_time = 0;
    return 1;
}

dword FLY::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_count || !m_158)
        return -1;

    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 0x0A);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    for (dword i = 0; i < 32; ++i)
        m_service->v11(m_particles[i].x, m_particles[i].y, m_particles[i].z, 0.02f,
                       (dword)m_texture, 1.0f, 1, 1, 0);

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}

dword FLY::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return -1;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        dword * values = (dword *)&message->reserved;

        m_pos[0] = *(float *)values++;
        m_dir[0] = 0.0f;
        m_pos[1] = *(float *)values++;
        m_pos[2] = *(float *)values;
        m_dir[1] = 1.0f;
        m_dir[2] = 0.0f;

        for (dword i = 0; i < 32; ++i)
        {
            double phase;

            m_particles[i].x = m_pos[0];
            m_particles[i].y = m_pos[0];
            m_particles[i].z = m_pos[0];

            phase = rand() * 6.28318530718;
            m_particles[i].c0 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[i].c1 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[i].c2 = phase * 0.00003051850947599719;
        }

        float centre[3];

        centre[0] = m_pos[0];
        centre[1] = m_pos[2];
        centre[2] = m_pos[2];

        m_count = m_particles_api->v01("fly", centre, 1);
    }
    return 1;
}

dword FLY::Realize(dword delta)
{
    FLY_VEC3 v = m_node->pos;

    m_158 = 1;

    float dz = v.z - m_pos[2];
    float dx = v.x - m_pos[0];

    m_dist2 = dx * dx + dz * dz;

    if (m_dist2 >= 12.0f)
        m_158 = 0;

    if (m_dist2 >= 1.0f)
    {
        if (m_count > 0)
            m_particles_api->v03((dword)m_count, 0);

        m_count = -1;
    }
    else if (m_count < 0)
    {
        FLY_VEC3 centre;

        centre.x = m_pos[0];
        centre.y = m_pos[2];
        centre.z = m_pos[2];

        m_count = m_particles_api->v01("fly", (float *)&centre, 1);
    }

    if (m_count == 0)
        return -1;

    m_time += delta;

    for (dword i = 0; i < 32; ++i)
    {
        float t = (float)m_time;

        m_particles[i].y = (float)((sin(t * m_particles[i].c2 * 0.5f * 0.001) +
                                    cos(t * m_particles[i].c1 * 0.001)) * 0.1) + m_pos[1];
        m_particles[i].z = (float)((sin(t * m_particles[i].c0 * 0.6f * 0.001) +
                                    sin(t * m_particles[i].c2 * 0.001)) * 0.1) + m_pos[2];
        m_particles[i].x = (float)((sin(t * m_particles[i].c1 * 0.4f * 0.001) +
                                    sin(t * m_particles[i].c0 * 0.001)) * 0.1) + m_pos[0];
    }
    return 1;
}
