#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FIREPLACE2.h"

FIREPLACE2_BASE::FIREPLACE2_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIREPLACE2_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIREPLACE2_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIREPLACE2_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIREPLACE2_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    m_pos.bits[0] = a;
    m_pos.bits[1] = b;
    m_pos.bits[2] = c;
    m_dir.bits[0] = d;
    m_dir.bits[1] = e;
    m_dir.bits[2] = f;
    return 1;
}

dword FIREPLACE2_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword FIREPLACE2_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIREPLACE2;
}

FIREPLACE2::~FIREPLACE2()
{
    if (m_16C >= 0)
        m_service2->v03(m_16C, 0);
    if (m_164 >= 0)
        m_renderer->v39(m_164);
    if (m_168 >= 0)
        m_renderer->v39(m_168);
}

dword FIREPLACE2::Init(void * api)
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
    m_170 = 0;
    m_188 = 0.0f;
    m_184 = 0.0f;
    m_18C = 0.0f;
    m_181 = 0;
    m_180 = 0;
    m_174 = 0;
    m_168 = -1;
    m_164 = -1;
    return 1;
}

dword FIREPLACE2::f4(dword a, dword b)
{
    (void)b;

    if (!m_180)
        return 0;

    m_170 += (long)a;

    if (m_170 >= 50)
    {
        m_170 = 0;

        if (++m_160 >= 16)
            m_160 = 0;

        m_184 += 0.25f;
        if (m_184 >= 1.0f)
        {
            m_184 = 0.0f;
            m_188 += 0.25f;
        }

        if (m_188 >= 1.0f)
            m_188 = 0.0f;
    }

    FIREPLACE2_VEC3 pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;

    float ca = (float)cos(m_dir.y);
    float sa = (float)sin(m_dir.y);

    m_renderer->v27(0x0F, 0);
    m_renderer->v27(0x1B, 1);
    m_renderer->v27(0x13, 0x0A);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x0E, 0);

    FIREPLACE2_FACE face[3];
    float d = m_18C * -0.5f;

    face[0].x = d * ca + pos.x;
    face[0].y = m_190 + pos.y;
    face[0].z = pos.z - d * sa;
    face[0].u = 0.5f;
    face[0].color = 0xFFFFFF;
    face[0].back = 0xFF000000;
    face[0].tw = m_184;
    face[0].th = m_188;

    face[1].x = d * ca + pos.x;
    face[1].y = pos.y;
    face[1].z = pos.z - d * sa;
    face[1].u = 0.5f;
    face[1].color = 0xFFFFFF;
    face[1].back = 0xFF000000;
    face[1].tw = m_184;
    face[1].th = m_188 + 0.25f;

    float e = m_18C * 0.5f;
    face[2].x = e * ca + pos.x;
    face[2].y = pos.y;
    face[2].z = pos.z - e * sa;
    face[2].u = 0.5f;
    face[2].color = 0xFFFFFF;
    face[2].back = 0xFF000000;
    face[2].tw = m_184 + 0.25f;
    face[2].th = m_188 + 0.25f;

    m_renderer->v10((dword)m_15C, &face[0], 0);

    float e2 = m_18C * 0.5f;
    face[1].x = e2 * ca + pos.x;
    face[1].y = pos.y;
    face[1].z = pos.z - e2 * sa;
    face[1].tw = m_184 + 0.25f;
    face[1].th = m_188 + 0.25f;

    face[2].x = e2 * ca + pos.x;
    face[2].y = m_190 + pos.y;
    face[2].z = pos.z - e2 * sa;
    face[2].tw = m_184 + 0.25f;
    face[2].th = m_188;

    m_renderer->v10((dword)m_15C, &face[0], 0);

    m_renderer->v27(0x0E, 1);
    m_renderer->v27(0x1B, 0);
    return 1;
}

dword FIREPLACE2::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return (dword)-1;

    MESSAGE_HEAD head = message->head;
    FIREPLACE2_VEC3 colour;
    float px, py, pz;

    if (head.type == 0x0D)
    {
        FIREPLACE2_MESSAGE_0D * payload =
            (FIREPLACE2_MESSAGE_0D *)&message->reserved;
        m_178 = payload->m_178;
        m_17C = payload->m_17C;
        m_174 = payload->m_174;
        m_178 -= m_18C;
        m_17C -= m_190;
    }
    else if (head.type == 0x0E)
    {
        FIREPLACE2_MESSAGE_0E * payload =
            (FIREPLACE2_MESSAGE_0E *)&message->reserved;
        m_pos.x = payload->x;
        m_pos.y = payload->y;
        m_pos.z = payload->z;
        m_dir.y = payload->dirY;
        m_18C = payload->m_18C;
        m_190 = payload->m_190;

        if (m_18C == 0.0f)
            return 0;
        if (m_190 == 0.0f)
            return 0;

        px = m_18C * 0.5f + m_pos.x + 0.06f;
        py = m_190 * 0.5f + m_pos.y + 0.09f;
        pz = m_pos.z - 0.15f;

        FIREPLACE2_STATE * state = (FIREPLACE2_STATE *)m_renderer->v29();
        state->m_00 = 0;
        state->m_08 = 0;
        state->m_0C = 0.33f;
        colour.x = 1.0f;
        colour.y = 1.0f;
        colour.z = 1.0f;
        state->colour = colour;
        m_renderer->v30();

        m_168 = (long)m_renderer->v38();
        if (m_168 >= 0)
        {
            float pz2 = pz + 0.7f;
            FIREPLACE2_NODE * node = (FIREPLACE2_NODE *)m_renderer->v40((dword)m_168);

            node->m_kind = 2;
            m_194 = node;
            node->pos.x = px;
            node->pos.y = py;
            node->pos.z = pz2;
            colour.x = 1.0f;
            colour.y = 0.46f;
            colour.z = 0.2f;
            node->colour = colour;
            node->m_30 = 0.0f;
            node->m_34 = 3.0f;
        }
        m_180 = 1;
        return 1;
    }

    m_180 = 1;
    return 1;
}

dword FIREPLACE2::Realize(dword delta)
{
    if (!m_180)
        return (dword)-1;

    if (!m_181)
    {
        m_181 = 1;
        return 0;
    }

    rand();
    m_181 = 0;

    long frames = m_174;
    if (frames > 0)
    {
        double ddelta = (double)delta;
        double dframes = (double)frames;
        double ratio = ddelta / dframes;
        float dx = (float)(ratio * m_178);
        m_178 -= dx;
        float dz = (float)(ratio * m_17C);
        m_17C -= dz;
        m_18C += dx;
        m_190 += dz;

        if (m_194->m_30 < 0.75f)
            m_194->m_30 = (float)((0.75f - m_194->m_30) * ddelta / dframes + m_194->m_30);

        m_174 = frames - (long)delta;
    }
    return 1;
}
