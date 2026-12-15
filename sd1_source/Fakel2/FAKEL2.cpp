#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FAKEL2.h"

FAKEL2_BASE::FAKEL2_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FAKEL2_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FAKEL2_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FAKEL2_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FAKEL2_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword FAKEL2_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FAKEL2_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FAKEL2;
}

dword FAKEL2::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_service1 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_service1)
        return 0;

    m_service2 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(3));
    if (!m_service2)
        return 0;

    m_flags = 0x19;

    m_texture = (long)m_service1->v06("fire1.tf");
    if (m_texture <= 0)
        return 0;

    m_frame = 0;
    m_clock = 0;
    m_170 = 0.0f;
    m_alive = 0;
    m_node = null;
    m_fireHandle = -1;
    return 1;
}

dword FAKEL2::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_alive)
        return 0;

    FAKEL2_NODE * node = m_node;

    if (node)
    {
        const float wx = m_matrix[8] * ((float *)m_scale)[2] + m_matrix[4] * ((float *)m_scale)[1] + m_matrix[0] * ((float *)m_scale)[0] + m_matrix[12];
        const float wy = m_matrix[9] * ((float *)m_scale)[2] + m_matrix[5] * ((float *)m_scale)[1] + m_matrix[1] * ((float *)m_scale)[0] + m_matrix[13];
        const float wz = m_matrix[10] * ((float *)m_scale)[2] + m_matrix[6] * ((float *)m_scale)[1] + m_matrix[2] * ((float *)m_scale)[0] + m_matrix[14];
        FAKEL2_TARGET * target = m_target;

        node->m_30 = 0.2f;

        m_pos.x = node->m_x = target->m_view[8] * wz + target->m_view[4] * wy + target->m_view[0] * wx + target->m_view[12];
        m_pos.y = node->m_y = target->m_view[9] * wz + target->m_view[5] * wy + target->m_view[1] * wx + target->m_view[13];
        m_pos.z = node->m_z = target->m_view[10] * wz + target->m_view[6] * wy + target->m_view[2] * wx + target->m_view[14];
    }

    FAKEL2_VEC3 pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y + 0.125f - 0.02f;
    pos.z = m_pos.z;

    if (m_fireHandle >= 0)
        m_service2->v02(m_fireHandle, 0, (float *)&pos);

    m_service1->v27(0x0F, 0);
    m_service1->v27(0x1B, 1);
    m_service1->v27(0x13, 0x0A);
    m_service1->v27(0x14, 2);
    m_service1->v27(0x0E, 0);
    m_service1->v11(pos.x, pos.y, pos.z, 0.25f, m_texture, 1.0f, 4, 4, m_frame);
    m_service1->v27(0x0E, 1);
    m_service1->v27(0x1B, 0);
    return 1;
}

dword FAKEL2::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head;
    FAKEL2_VEC3 pos;
    dword v21out;
    long count;
    long i;

    if (!message)
        return -1;

    head = message->head;

    if (head.type == 0x0E)
    {
        FAKEL2_FRAME * frame;
        FAKEL2_VEC3 colour;

        m_170 = 0.25f;
        m_174 = 0.25f;
        m_target = (FAKEL2_TARGET *)((VAPI *)m_api)->v40(message->reserved);
        count = m_service1->v20(m_target->m_texture);

        if (count > 0)
        {
            i = 0;
            bool found = false;
            while (true)
            {
                frame = (FAKEL2_FRAME *)m_service1->v21(
                    (float *)&m_scale, (float *)&v21out, m_target->m_texture, i);

                int r = memcmp(frame->name, "fkl", 4);

                if (!r)
                {
                    found = true;
                    break;
                }

                if (++i >= count)
                    break;
            }

            if (found)
            {
                m_matrix = frame->matrix;

                const float fx = frame->x;
                const float fy = frame->y;
                const float fz = frame->z;

                m_pos.x = fx;
                m_pos.y = fy;
                m_pos.z = fz;

                pos.x = fx;
                pos.y = fy;
                pos.z = fz;

                m_spawnHandle = m_service1->v38();
                if (m_spawnHandle >= 0)
                {
                    m_node = (FAKEL2_NODE *)((VAPI *)m_api)->v40(m_spawnHandle);
                    m_node->m_kind = 2;
                    m_node->m_x = pos.x;
                    m_node->m_y = pos.y;
                    m_node->m_z = pos.z;
                    colour.x = 1.0f;
                    colour.y = 0.46f;
                    colour.z = 0.3f;
                    m_node->m_colour = colour;
                    m_node->m_30 = 0.0f;
                    m_node->m_34 = 2.0f;
                }
            }
        }
    }

    m_angle.x = 0.0f;
    m_angle.z = 0.0f;
    m_angle.y = 1.0f;
    m_fireHandle = m_service2->v01("fire_fkl", (float *)&pos, 1);
    m_alive = 1;
    return 1;
}

dword FAKEL2::Realize(dword delta)
{
    m_clock += delta;
    if (m_clock >= 100)
    {
        m_clock = 0;
        if (++m_frame >= 16)
            m_frame = 0;
    }
    return 1;
}






