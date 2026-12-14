#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FIRE1.h"

FIRE1_BASE::FIRE1_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIRE1_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIRE1_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIRE1_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE1_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword FIRE1_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FIRE1_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIRE1;
}

dword FIRE1::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_renderer)
        return 0;

    m_service2 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(3));
    if (!m_service2)
        return 0;

    m_flags = 0x19;
    m_15C = (long)m_renderer->v06("fire2.tf");
    if (m_15C <= 0)
        return 0;

    m_160 = 0;
    m_174 = 0;
    m_170 = 0;
    m_180 = 0.0f;
    m_17C = 0.0f;
    m_184 = 0.0f;
    m_178 = 0;
    return 1;
}

dword FIRE1::f4(dword a, dword b)
{
    (void)b;

    if (!m_178)
        return 0;

    m_170 += (long)a;

    if (m_170 >= 50)
    {
        m_170 = 0;

        if (++m_160 >= 16)
            m_160 = 0;

        m_17C += 0.25f;
        if (m_17C >= 1.0f)
        {
            m_17C = 0.0f;
            m_180 += 0.25f;
        }

        if (m_180 >= 1.0f)
            m_180 = 0.0f;
    }

    FIRE1_VEC3 pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;

    m_renderer->v27(0x0F, 0);
    m_renderer->v27(0x1B, 1);
    m_renderer->v27(0x13, 0x0A);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x0E, 0);

    FIRE1_FACE face[3];

    face[0].x = pos.x;
    face[0].y = pos.y + m_184;
    face[0].z = pos.z;
    face[0].u = 0.5f;
    face[0].color = 0xFFFFFF;
    face[0].back = 0xFF000000;
    face[0].tw = m_17C;
    face[0].th = m_180;

    face[1].x = pos.x;
    face[1].y = pos.y;
    face[1].z = pos.z;
    face[1].u = 0.5f;
    face[1].color = 0xFFFFFF;
    face[1].back = 0xFF000000;
    face[1].tw = m_17C;
    face[1].th = m_180 + 0.25f;

    face[2].x = pos.x + m_188;
    face[2].y = pos.y;
    face[2].z = pos.z + m_18C;
    face[2].u = 0.5f;
    face[2].color = 0xFFFFFF;
    face[2].back = 0xFF000000;
    face[2].tw = m_17C + 0.25f;
    face[2].th = m_180 + 0.25f;

    m_renderer->v10((dword)m_15C, &face[0], 0);

    face[0].x = pos.x;
    face[0].y = pos.y + m_184;
    face[0].z = pos.z;
    face[0].u = 0.5f;
    face[0].color = 0xFFFFFF;
    face[0].back = 0xFF000000;
    face[0].tw = m_17C;
    face[0].th = m_180;

    face[1].x = pos.x + m_188;
    face[1].y = pos.y;
    face[1].z = pos.z + m_18C;
    face[1].u = 0.5f;
    face[1].color = 0xFFFFFF;
    face[1].back = 0xFF000000;
    face[1].tw = m_17C + 0.25f;
    face[1].th = m_180 + 0.25f;

    face[2].x = pos.x + m_188;
    face[2].y = pos.y + m_184;
    face[2].z = pos.z + m_18C;
    face[2].u = 0.5f;
    face[2].color = 0xFFFFFF;
    face[2].back = 0xFF000000;
    face[2].tw = m_17C + 0.25f;
    face[2].th = m_180;

    m_renderer->v10((dword)m_15C, &face[0], 0);

    m_renderer->v27(0x0E, 1);
    m_renderer->v27(0x1B, 0);
    return 1;
}

dword FIRE1::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return (dword)-1;

    FIRE1_VEC3 pos;
    dword * values;
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        values = (dword *)&message->reserved;

        m_pos.x = *(float *)values++;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values++;

        float radius = *(float *)values++;
        m_184 = *(float *)values++;
        float angle = *(float *)values;

        if (radius == 0.0f)
            return 0;
        if (m_184 == 0.0f)
            return 0;

        m_188 = (float)cos(angle) * radius;
        m_18C = (float)sin(angle) * radius;

        float px = radius * 0.5f + m_pos.x + 0.06f;
        float py = m_184 * 0.5f + m_pos.y + 0.09f;
        float pz = m_pos.z - 0.15f;
        pos.x = px;
        pos.y = py;
        pos.z = pz;

        FIRE1_VEC3 colour;
        colour.x = 1.0f;
        colour.y = 1.0f;
        colour.z = 1.0f;

        FIRE1_STATE * state = (FIRE1_STATE *)m_renderer->v29();
        state->m_00 = 0;
        state->m_08 = 0;
        state->m_0C = 0.33f;
        state->m_10 = colour.x;
        state->m_14 = colour.y;
        state->m_18 = colour.z;
        m_renderer->v30();

        m_164 = (long)m_renderer->v38();
        if (m_164 >= 0)
        {
            FIRE1_NODE * node = (FIRE1_NODE *)m_renderer->v40((dword)m_164);

            node->m_kind = 1;
            node->pos = pos;
            node->m_30 = 3.0f;
            node->m_34 = 1.0f;
            colour.x = 1.0f;
            colour.y = 0.46f;
            colour.z = 0.2f;
            node->colour = colour;
        }

        m_168 = (long)m_renderer->v38();
        if (m_168 >= 0)
        {
            pos.z += 0.7f;
            FIRE1_NODE * node = (FIRE1_NODE *)m_renderer->v40((dword)m_168);

            m_190 = node;
            node->m_kind = 2;
            node->pos = pos;
            node->m_30 = 0.8f;
            node->m_34 = 1.0f;
            colour.x = 1.0f;
            colour.y = 0.46f;
            colour.z = 0.2f;
            node->colour = colour;
        }
    }

    m_dir.x = 0.0f;
    m_dir.y = 1.0f;
    m_dir.z = 0.0f;

    m_16C = (long)m_service2->v01("fire_tn", (float *)&pos, 1);
    m_178 = 1;
    return 1;
}

dword FIRE1::Realize(dword delta)
{
    if (!m_178)
        return (dword)-1;

    m_174 += delta;

    if (m_174 >= (dword)rand() * 100 / 32767 + 100)
    {
        m_174 = 0;
        m_190->m_30 = (float)rand() * 0.0000076296274f + 0.75f;
    }
    return 1;
}
