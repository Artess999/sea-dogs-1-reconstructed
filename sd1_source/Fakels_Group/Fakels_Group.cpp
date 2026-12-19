#include <windows.h>
#include <string.h>
#include "Fakels_Group.h"

FAKELS_GROUP_BASE::FAKELS_GROUP_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FAKELS_GROUP_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FAKELS_GROUP_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FAKELS_GROUP_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FAKELS_GROUP_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    m_bits[0] = a;
    m_bits[1] = b;
    m_bits[2] = c;
    m_bits[3] = d;
    m_bits[4] = e;
    m_bits[5] = f;
    return 1;
}

dword FAKELS_GROUP_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword FAKELS_GROUP_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FAKELS_GROUP;
}

dword FAKELS_GROUP::Init(void * api)
{
    m_5E8 = 0;
    m_5EC = 0;
    m_model = -1;
    m_5FC = 0.2f;
    m_564 = 0;
    m_5F8 = 0;
    m_5F4 = 0;

    m_api = (VAPI *)api;
    m_renderer = (SERVICE *)m_api->v59(m_api->v50(), 2);
    m_flags = 0x13;

    memset(m_handles, -1, 0x100);
    memset(m_state, 0, 0x80);
    return 1;
}

FAKELS_GROUP::~FAKELS_GROUP()
{
    for (long i = 0; i < 64; ++i)
    {
        if (m_handles[i] >= 0)
            m_renderer->v39(m_handles[i]);
    }
}

dword FAKELS_GROUP::ProcessMessage(MESSAGE * message)
{
    char tag[4];
    MESSAGE_HEAD head;
    long frames;
    dword valA;
    FGROUP_POINT posStatic;
    float * out1;
    FGROUP_POINT posAnim;
    dword valB;
    dword valC;
    dword valD;
    dword valE;
    dword out2;
    char name[64];

    if (!message)
        return -1;

    head = message->head;

    if (head.type == 0x0E)
    {
        memset(name, 0, 64);

        FGROUP_MESSAGE_0E * payload =
            (FGROUP_MESSAGE_0E *)&message->argument;
        memcpy(tag, payload->tag, 3);
        tag[3] = 0;

        dword len = payload->len;
        memcpy(name, payload->name, len);

        FGROUP_MESSAGE_TAIL * tail =
            (FGROUP_MESSAGE_TAIL *)&payload->name[len];
        valA = tail->valA;
        valB = tail->valB;
        valC = tail->valC;
        valD = tail->valD;
        valE = tail->valE;
        m_model = tail->model;
        m_5FC = tail->m_5FC;

        m_5F0 = m_renderer->v06(name);
        if (m_5F0 < 0)
            return 0;

        frames = m_renderer->v20(m_model);
        FGROUP_FRAME * frame;
        for (long i = 0; i < frames; ++i)
        {
            frame = (FGROUP_FRAME *)m_renderer->v21(&out1, &out2, m_model, i);
            if (strncmp(frame->name, tag, 3) != 0)
                continue;

            if (m_5EC >= 64)
                continue;

            if (frame->m_00 == 0)
            {
                posStatic.x = frame->x;
                posStatic.y = frame->y + m_5FC * 0.5f;
                posStatic.z = frame->z;
                m_points[m_5EC] = posStatic;
            }
            else
            {
                float * scale = out1;

                float x = frame->matrix[4] * scale[1];
                x = x + frame->matrix[8] * scale[2];
                x = x + frame->matrix[0] * scale[0];
                posAnim.x = x + frame->matrix[12];

                float y = frame->matrix[5] * scale[1];
                y = y + frame->matrix[1] * scale[0];
                y = y + frame->matrix[9] * scale[2];
                y = y + frame->matrix[13];
                posAnim.y = y + m_5FC * 0.5f;

                float z = frame->matrix[6] * scale[1];
                z = z + frame->matrix[2] * scale[0];
                z = z + frame->matrix[10] * scale[2];
                posAnim.z = z + frame->matrix[14];

                m_points[m_5EC] = posAnim;
                m_state[m_5EC] = (word)i;
                m_564 = 1;
            }

            m_handles[m_5EC] = m_renderer->v38();
            if (m_handles[m_5EC] >= 0)
            {
                FGROUP_NODE * node = (FGROUP_NODE *)m_renderer->v40(m_handles[m_5EC]);

                node->pos = m_points[m_5EC];
                node->m_34 = valA;
                node->m_30 = valB;
                node->m_24 = valC;
                node->m_28 = valD;
                node->m_2C = valE;
            }
            ++m_5EC;
        }

        if (m_5EC > 0)
            m_5E8 = 1;
    }
    return 1;
}

dword FAKELS_GROUP::Realize(dword delta)
{
    if (!m_5E8)
        return 0;

    m_5F8 += delta;
    if (m_5F8 >= 100)
    {
        m_5F8 = 0;
        if (++m_5F4 >= 16)
            m_5F4 = 0;
    }

    if (m_564 && m_5EC > 0)
    {
        float * out1;
        dword out2;

        for (long i = 0; i < m_5EC; ++i)
        {
            if (m_state[i])
            {
                FGROUP_FRAME * frame = (FGROUP_FRAME *)m_renderer->v21(
                    &out1, &out2, m_model, m_state[i]);
                float * matrix = frame->matrix;
                float * scale = out1;
                FGROUP_POINT pt;

                float x = matrix[4] * scale[1];
                x = x + matrix[8] * scale[2];
                x = x + matrix[0] * scale[0];
                pt.x = x + matrix[12];

                float y = matrix[5] * scale[1];
                y = y + matrix[1] * scale[0];
                y = y + matrix[9] * scale[2];
                y = y + matrix[13];
                pt.y = y + m_5FC * 0.5f;

                float z = matrix[6] * scale[1];
                z = z + matrix[2] * scale[0];
                z = z + matrix[10] * scale[2];
                pt.z = z + matrix[14];

                m_points[i] = pt;

                FGROUP_NODE * node = (FGROUP_NODE *)m_renderer->v40(m_handles[i]);
                node->pos = m_points[i];
            }
        }
    }
    return 1;
}

dword FAKELS_GROUP::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_5E8)
        return 0;
    if (!m_points)
        return 0;

    m_renderer->v27(0x0F, 0);
    m_renderer->v27(0x1B, 1);
    m_renderer->v27(0x13, 0x0A);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x0E, 0);

    for (long i = 0; i < m_5EC; ++i)
    {
        m_renderer->v11(m_points[i].x, m_points[i].y, m_points[i].z,
                        m_5FC, m_5F0, 1.0f, 4, 4, m_5F4);
    }

    m_renderer->v27(0x0E, 1);
    m_renderer->v27(0x1B, 0);
    return 1;
}
