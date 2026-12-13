#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "ANIMAL.h"

ANIMAL_BASE::ANIMAL_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword ANIMAL_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword ANIMAL_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword ANIMAL_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword ANIMAL_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword ANIMAL_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword ANIMAL_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new ANIMAL;
}

dword ANIMAL::Init(void * api)
{
    float rnd;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 0x12;

    m_service1 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_service1)
        return 0;

    m_service2 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(3));
    if (!m_service1)
        return 0;

    m_handle = (long)((VAPI *)m_api)->v06(1, "albatros.cff");
    if (m_handle >= 0)
    {
        m_134 = (float)m_service1->v19(m_handle, m_11C, m_110);
        memset(m_128, 0, 0x0C);
    }

    m_178 = 0;
    m_15C = 0;
    m_160 = 0;
    m_164 = 0;
    m_184 = 1.0f;
    m_188 = 0.0f;
    m_194 = 0;
    m_198 = 0;
    m_19C = 0;
    m_168 = 2;
    m_16C = 1000;
    m_170 = 0;
    m_180 = 100.0f;

    rnd = (float)rand() * 0.00025f;
    m_1AC = rnd * (1.0f / 32767.0f) + 0.00015f;

    m_1B0 = (float)rand() * (0.002f / 32767.0f) - 0.001f;

    m_pos.y = (float)(rand() % 30) * 0.1f + 2.0f;
    m_pos.x = 0.0f;
    m_pos.z = 0.0f;

    rnd = (float)rand() * 0.0002f;
    m_18C = 0.0f;
    m_190 = 0.0f;
    m_1B0 = rnd * (1.0f / 32767.0f);
    return 1;
}

dword ANIMAL::Realize(dword delta)
{
    m_15C += delta;
    if (m_15C >= 100)
    {
        ++m_178;
        if (m_handle >= 0 && m_178 >= (long)m_158)
            m_178 = 1;
        m_15C = 0;
    }

    if ((rand() & 0xFFF) == 0xFFF)
    {
        ANIMAL_VEC3 pos(m_B4[0], m_B4[1], m_B4[2]);
        ANIMAL_VEC3 at = pos;

        m_service2->v01("seal", (float *)&at, 0);
    }

    m_160 += delta;
    if (m_160 >= m_164)
    {
        m_164 = rand() * 10000 / 32767 + 10000;
        m_160 = 0;
        m_188 = (float)rand() * (0.02f / 32767.0f) - 0.01f;
        m_184 = (float)rand() * (1.5f / 32767.0f) + 0.5f;
    }

    float step = (float)delta * m_1AC;
    float x = step * (float)sin(m_angle.y) + m_pos.x;
    m_pos.x = x;
    float z = step * (float)cos(m_angle.y) + m_pos.z;
    m_pos.z = z;

    if (m_pos.y < m_184)
        m_pos.y += 0.001f;
    if (m_pos.y > m_184)
        m_pos.y -= 0.001f;

    if (fabs(x - m_18C) > 10.0)
        m_pos.x = m_18C;
    if (fabs(z - m_190) > 10.0)
        m_pos.z = m_190;

    m_angle.y += (float)delta * m_1B0 + m_188;
    return 1;
}

dword ANIMAL::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return -1;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        m_pos.x = m_18C = *(float *)&message->reserved;
        m_pos.z = m_190 = *(float *)&message->argument;
    }
    return 1;
}
