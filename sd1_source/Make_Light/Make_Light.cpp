#include <windows.h>
#include "vec3.h"
#include <string.h>
#include "Make_Light.h"

dword g_eventData;

dword MAKE_LIGHT::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_service2 = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service2)
        return 0;

    m_160 = 0;
    m_164 = 0;
    for (int i = 0; i < 64; ++i)
    {
        m_entries[i].light = -1;
        m_entries[i].effect = -1;
    }
    return 1;
}

dword MAKE_LIGHT::ProcessMessage(MESSAGE * message)
{
    MESSAGE_HEAD head;
    long count;
    long i;
    long target;
    float a;
    float b;
    MAKE_LIGHT_FRAME * frame;
    char name[MAX_PATH];

    if (!message)
        return -1;

    head = message->head;

    if (head.type == 0x0E)
    {
        target = message->reserved;

        m_160 = 1;
        count = m_service->v20(target);

        for (i = 0; i < count; ++i)
        {
            frame = (MAKE_LIGHT_FRAME *)m_service->v21(&a, &b, target, i);

            if (frame->flags & 0x40)
                continue;

            memcpy(name, frame->name, 3);
            name[2] = 0;

            if (strcmp(name, "lm") == 0)
            {
                m_entries[m_164].effect = m_api->v35("fakel", 0x27, 0);
                VAPI_EVENT_OF(m_api)(m_api, 0x0E,
                    m_entries[m_164].effect, 0, "fff",
                    frame->pos.x, frame->pos.y, frame->pos.z);

                if (frame->name[2] == 'l')
                {
                    m_entries[m_164].light = m_service->v38();
                    if (m_entries[m_164].light >= 0)
                    {
                        MAKE_LIGHT_NODE * node = (MAKE_LIGHT_NODE *)
                            m_service->v40(m_entries[m_164].light);

                        node->m_34 = 1.8f;
                        node->m_30 = 0.3f;
                        node->pos = frame->pos;

                        VEC3_UNION colour;
                        colour.x = 0.9f;
                        colour.y = 0.36f;
                        colour.z = 0.1f;
                        node->colour = colour;
                    }
                }

                if (frame->name[3] == 'x')
                {
                    m_164++;
                    if (m_164 >= 64)
                        return 0;

                    m_entries[m_164].effect = m_api->v35("fly", 0x27, 0);
                    VAPI_EVENT_OF(m_api)(m_api, 0x0E,
                        m_entries[m_164].effect, 0, "fff",
                        frame->pos.x, frame->pos.y, frame->pos.z);
                }

                m_164++;
                if (m_164 >= 64)
                    return 0;
            }
        }
    }
    return 1;
}
