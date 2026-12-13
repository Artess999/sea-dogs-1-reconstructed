#include <windows.h>
#include "Linker.h"

LINKER_BASE::LINKER_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword LINKER_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword LINKER_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword LINKER_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword LINKER_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword LINKER_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword LINKER_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new LINKER;
}

dword LINKER::Init(void * api)
{
    m_170 = api;
    m_174 = (SERVICE *)((VAPI *)m_170)->v59(((VAPI *)api)->v50(2));

    m_15C = -1;
    m_158 = (dword)-1;
    m_160 = (dword)-1;
    m_flags = 0x11;
    m_164.z = 0.0f;
    m_164.y = 0.0f;
    m_164.x = 0.0f;
    return 1;
}

dword LINKER::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head = message->head;
    LINKER_MESSAGE * payload = (LINKER_MESSAGE *)&message->reserved;

    if (head.type == 0x0E)
    {
        dword * values = (dword *)&payload->reserved;

        m_158 = *values++;
        m_160 = *values++;
        m_164.x = *(float *)values++;
        m_164.y = *(float *)values++;
        m_164.z = *(float *)values;

        Entity * node = (Entity *)((VAPI *)m_170)->v40(m_158);

        if (node)
            m_15C = *(dword *)((char *)node + 0x10);

        Update();
    }
    return 1;
}

void LINKER::Update()
{
    float a;
    float b;
    float x = m_164.x;
    float y = m_164.y;
    float z = m_164.z;
    LINKER_MATRIX * matrix = (LINKER_MATRIX *)m_174->v21(&a, &b, (dword)m_15C, m_160);

    if (!matrix)
        return;

    x -= matrix->x;
    y -= matrix->y;
    z -= matrix->z;

    m_164.x = x * matrix->m00 + y * matrix->m01 + z * matrix->m02;
    m_164.y = x * matrix->m10 + y * matrix->m11 + z * matrix->m12;
    m_164.z = x * matrix->m20 + y * matrix->m21 + z * matrix->m22;
}

dword LINKER::Realize(dword delta)
{
    (void)delta;

    if (m_15C < 0)
        return 0;
    if ((long)m_160 < 0)
        return 0;

    float a;
    float b;
    LINKER_MATRIX * matrix = (LINKER_MATRIX *)m_174->v21(&a, &b, (dword)m_15C, m_160);

    if (!matrix)
        return 0;

    m_pos.x = m_164.x * matrix->m00 + m_164.y * matrix->m10 + m_164.z * matrix->m20 + matrix->x;
    m_pos.y = m_164.x * matrix->m01 + m_164.y * matrix->m11 + m_164.z * matrix->m21 + matrix->y;
    m_pos.z = m_164.x * matrix->m02 + m_164.y * matrix->m12 + m_164.z * matrix->m22 + matrix->z;
    return 1;
}
