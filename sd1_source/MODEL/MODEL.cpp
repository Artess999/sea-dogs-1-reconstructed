#include <windows.h>
#include "MODEL.h"

MODEL_BASE::MODEL_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword MODEL_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword MODEL_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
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

dword MODEL_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword MODEL_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword MODEL_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword MODEL_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new MODEL;
}

dword MODEL::Init(void * api)
{
    m_158 = api;
    if (!api)
        return 0;

    if (!(m_15C = ((VAPI *)m_158)->v59(((VAPI *)api)->v50(2))))
        return 0;

    m_flags |= 0x18;
    return 1;
}

dword MODEL::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    dword * values = (dword *)&message->reserved;
    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x1A:
    {
        if (m_handle >= 0)
        {
            ((VAPI *)m_158)->v08(m_handle);
            m_handle = -1;
            m_flags &= ~2;
        }

        if ((m_handle = ((VAPI *)m_158)->v06(1, &values[1])) >= 0)
        {
            m_flags |= 2;
            m_134 = (float)((SERVICE *)m_15C)->v19(m_handle, m_11C, m_110);
            memset(m_128, 0, 0x0C);
            return 0;
        }
        return (dword)-1;
    }
    case 0x1B:
    {
        m_pos.x = *(float *)&values[1];
        m_pos.y = *(float *)&values[2];
        m_pos.z = *(float *)&values[3];

        values += 1;
        values += 4;

        m_dir.x = *(float *)&values[0];
        m_dir.y = *(float *)&values[1];
        m_dir.z = *(float *)&values[2];
        return 0;
    }
    default:
    {
        if (m_34 < 0)
            return 0;

        Entity * target = (Entity *)((VAPI *)m_158)->v40(m_34);
        if (!target)
            return 0;

        dword id = m_id;
        message->head.source = id;
        message->head.command = id;
        target->ProcessMessage(message);
        return 0;
    }
    }
}

dword MODEL::CreateState(dword state, dword mode)
{
    (void)mode;
    m_158 = (void *)state;
    return 0;
}
