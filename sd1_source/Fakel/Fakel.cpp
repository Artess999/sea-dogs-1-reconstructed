#include <windows.h>
#include <stdlib.h>
#include "Fakel.h"

FAKEL_BASE::FAKEL_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FAKEL_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FAKEL_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FAKEL_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FAKEL_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword FAKEL_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FAKEL_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FAKEL;
}

dword FAKEL::Init(void * api)
{
    m_170 = api;
    if (!api)
        return 0;

    m_174 = (SERVICE *)((VAPI *)m_170)->v59(((VAPI *)api)->v50(2));
    if (!m_174)
        return 0;

    m_flags = 0x11;
    m_15C = m_174->v06("fire1.tf");
    if (m_15C == -1)
        return 0;

    m_16C = 0.07f;
    m_158 = 0;
    m_160 = 0;
    m_168 = 0;
    m_164 = 0;

    long frame = 16 * rand() / 0x7FFF;

    m_164 = frame;
    if (frame > 15)
        m_164 = 15;
    return 1;
}

dword FAKEL::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    if (!m_160)
        return -1;

    FAKEL_VEC3 pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_16C;
    pos.z = m_pos.z;

    m_174->v27(0x0F, 0);
    m_174->v27(0x1B, 1);
    m_174->v27(0x13, 0x0A);
    m_174->v27(0x14, 2);
    m_174->v27(0x0E, 0);
    m_174->v11(pos.x, pos.y, pos.z, 0.2f, (dword)m_15C, 1.0f, 4, 4,
               (dword)m_164);
    m_174->v27(0x0E, 1);
    m_174->v27(0x1B, 0);
    return 1;
}

dword FAKEL::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return -1;

    MESSAGE_HEAD head = message->head;
    dword * values = (dword *)&message->reserved;

    if (head.type == 0x0E)
    {
        m_pos.x = *(float *)values++;
        m_dir.x = 0.0f;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;
        m_16C = 0.07f;
        m_160 = 1;
    }
    return 1;
}

dword FAKEL::Realize(dword delta)
{
    if (!m_160)
        return -1;

    m_168 += delta;
    if (m_168 >= 0x64)
    {
        m_164++;
        m_168 = 0;
        if (m_164 >= 0x10)
            m_164 = 0;
    }
    return 1;
}
