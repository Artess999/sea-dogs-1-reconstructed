#include <windows.h>
#include <math.h>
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
        m_particles[i].kind = 1;
        m_particles[i].mode = 2;
        m_particles[i].life = 2.0f;
    }
    return 1;
}

dword FIRE::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    dword * values = (dword *)&message->reserved;

    if (head.type == 0x0E)
    {
        dword id = *values++;

        m_20 = id;
        if (id == (dword)-1)
            m_timer = -1;

        m_pos.x = *(float *)values++;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values;

        FIRE_NODE * node = (FIRE_NODE *)((VAPI *)m_api)->v40(id);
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

    FIRE_VEC3 pos = m_pos;
    dword out = 0;

    m_service->v36(&pos, &out);

    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 0x0A);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    for (long i = 49; i >= 0; --i)
    {
        FIRE_PARTICLE * p = &m_particles[i];

        if (p->life < 1.0f)
        {
            int n = (int)(p->life * 12.0f);

            m_service->v11(p->pos.x, p->pos.y, p->pos.z, 0.07f, m_handle, 1.0f, 4, 4, n);
        }
    }

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}

dword FIRE::Realize(dword delta)
{
    (void)delta;
    return 0;
}
