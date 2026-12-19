#include <windows.h>
#include "Marker.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new MARKER;
}

MARKER::MARKER()
{
}


MARKER::~MARKER()
{
}

dword MARKER::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)api)->v50(), 2);
    if (!m_service)
        return 0;

    for (dword i = 0; i < 16; ++i)
    {
        m_entries[i].m_api = m_api;
        m_entries[i].m_service = m_service;
    }

    m_flags |= 1;
    return 1;
}

dword MARKER::ProcessMessage(MESSAGE * message)
{
    int i;

    if (message->head.type == 0x0E)
    {
        message = (MESSAGE *)&message->reserved;
        dword id = ((MESSAGE_PAYLOAD_WORD *)message)->word0;
        char flag = (char)((MESSAGE_PAYLOAD_WORD *)message)->word1;

        if (flag)
        {
            for (i = 0; i < 16; ++i)
                m_entries[i].Kill();

            for (i = 0; i < 16; ++i)
                if (id == m_entries[i].m_target)
                {
                    m_entries[i].Spawn(id);
                    return 0;
                }

            for (i = 0; i < 16; ++i)
                if (m_entries[i].m_dead)
                {
                    m_entries[i].Spawn(id);
                    return 0;
                }
        }
        else if (id != (dword)-1)
        {
            for (i = 0; i < 16; ++i)
                if (id == m_entries[i].m_target)
                    m_entries[i].Kill();
        }
        else
        {
            for (i = 0; i < 16; ++i)
                m_entries[i].Kill();
        }
    }
    return 0;
}

dword MARKER::f4(dword a, dword b)
{
    if (b != 0)
        return 0;

    float step = (float)a * 0.001f;

    m_service->v27(0x15, 4);
    m_service->v27(0x0F, 0);
    m_service->v27(0x13, 5);
    m_service->v27(0x14, 6);
    m_service->v27(0x1B, 1);
    m_service->v27(0x0E, 0);

    for (dword i = 0; i < 16; ++i)
        m_entries[i].Realize(step);

    m_service->v27(0x1B, 0);
    m_service->v27(0x0E, 1);
    m_service->v27(0x15, 2);
    return 0;
}

dword MARKER::Realize(dword delta)
{
    (void)delta;
    return 0;
}
