#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FIRE2.h"

FIRE2_BASE::FIRE2_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIRE2_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIRE2_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIRE2_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE2_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword FIRE2_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FIRE2_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIRE2;
}

dword FIRE2::Init(void * api)
{
    char name[260];
    bool variant;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_service)
        return 0;

    m_flags = 0x13;

    if ((float)rand() * (1.0f / 32767.0f) > 0.5f)
        variant = 0;
    else
        variant = 1;
    wsprintf(name, "svecha%d.cff", variant);

    m_handle = ((VAPI *)m_api)->v06(1, name);
    if (m_handle >= 0)
    {
        m_134 = (float)m_service->v19(m_handle, m_11C, m_110);
        memset(m_128, 0, 0x0C);
    }

    m_texture[0] = m_service->v06("fire3.tf");
    if (m_texture[0] == -1)
        return 0;

    m_texture[1] = m_service->v06("fire4.tf");
    if (m_texture[1] == -1)
        return 0;

    m_178 = 0.07f;
    m_158 = 0;
    m_168 = 0;
    m_174 = 0;
    m_170 = 0;
    m_16C = 0;
    return 1;
}

dword FIRE2::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    FIRE2_VEC3 pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_178;
    pos.z = m_pos.z;

    m_service->v26(m_id);

    if (!m_168)
        return -1;

    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 0x0A);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    m_service->v11(pos.x, pos.y, pos.z, 0.05f, m_texture[m_158], 1.0f, 4, 4, m_16C);

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}

dword FIRE2::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return -1;

    dword * values;
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        values = (dword *)&message->reserved;

        m_pos.x = *(float *)values++;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values;

        m_dir.x = 0.0f;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;

        long frames = m_service->v20(m_handle);

        for (long i = 0; i < frames; ++i)
        {
            float a;
            float b;
            FIRE2_FRAME * frame = (FIRE2_FRAME *)m_service->v21(&a, &b, m_handle, i);

            if (!memcmp(frame->name, "up", 3))
            {
                m_178 = frame->value + 0.025f;
                break;
            }
        }
        m_168 = 1;
    }
    return 1;
}

dword FIRE2::Realize(dword delta)
{
    if (!m_168)
        return -1;

    m_174 += (long)delta;

    if (m_174 >= 100)
    {
        m_174 = 0;

        if (++m_16C >= 16)
        {
            m_16C = 0;

            if (++m_170 >= 16)
            {
                m_170 = 0;
                m_158 = 1;
                return 0;
            }

            if (m_158)
                m_158 = 0;
        }
    }
    return 1;
}
