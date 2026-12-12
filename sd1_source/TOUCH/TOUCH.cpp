#include <windows.h>
#include "TOUCH.h"

dword TOUCH::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_service)
        return 0;

    m_api->v64(1, (void *)m_field4, 1, 0xF, 0x10);
    m_api->v64(1, (void *)m_field4, 2, 0xF, 0x10);
    m_count = 0;
    return 1;
}

dword TOUCH::Realize(dword delta)
{
    float step = (float)delta * 0.001f;

    for (long i = 0; i < m_count; ++i)
    {
        SCENE * scene = (SCENE *)m_items[i];
        scene->s11(step);
    }

    for (long j = 0; j < m_count; ++j)
    {
        SCENE * scene = (SCENE *)m_items[j];
        volatile dword * dst = scene->dst;
        const volatile dword * src = scene->src;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        m_service->v37(scene->id);
    }
    return 1;
}

dword TOUCH::ProcessMessage(MESSAGE * message)
{
    if (!message)
    {
        return 0;
    }
    else
    {
        struct MESSAGE_HEAD
        {
            dword id;
            dword type;
            dword source;
            dword command;
        };
        MESSAGE_HEAD msg = *(MESSAGE_HEAD *)message;

        dword type = msg.type;
        dword command = msg.command;

        if (type != 0x15)
            return 1;

        switch (command)
        {
        case 1:
        {
            dword scene_id = m_api->v40(message->argument);
            m_items[m_count] = scene_id;
            ++m_count;
            break;
        }
        case 2:
        {
            dword scene_id = m_api->v40(message->argument);
            for (long i = 0; i < m_count; ++i)
            {
                if (m_items[i] == scene_id)
                {
                    --m_count;
                    m_items[i] = m_items[m_count];
                    return 1;
                }
            }
            break;
        }
        }
        return 1;
    }
}


__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new TOUCH;
}

BOOL APIENTRY DllMain(HANDLE, DWORD, LPVOID)
{
    return TRUE;
}
// Hook smoke test: the pre-commit report refresh must cover TOUCH.
