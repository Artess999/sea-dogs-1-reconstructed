#include <windows.h>
#include "TOUCH.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TOUCH;
}

dword TOUCH::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_api->SetEvent(1, m_field4, 1, 0xF, 0x10);
    m_api->SetEvent(1, m_field4, 2, 0xF, 0x10);
    m_count = 0;
    return 1;
}

dword TOUCH::Execute(dword delta)
{
    float step = (float)delta * 0.001f;

    for (long i = 0; i < m_count; ++i)
    {
        SHIP_API *scene = (SHIP_API *)m_items[i];
        scene->OnWave(step);
    }

    for (long j = 0; j < m_count; ++j)
    {
        SHIP_API *scene = (SHIP_API *)m_items[j];
        scene->m_value[0] = scene->m_pos.x;
        scene->m_value[1] = scene->m_pos.y;
        scene->m_value[2] = scene->m_pos.z;
        scene->m_value[3] = scene->m_ang.x;
        scene->m_value[4] = scene->m_ang.y;
        scene->m_value[5] = scene->m_ang.z;
        m_service->UpdateEntityTransform(scene->m_id);
    }
    return 1;
}

dword TOUCH::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;

    dword type = msg.type;
    dword command = msg.command;

    if (type == 0x15)
    {
        switch (command)
        {
            case 1:
            {
                dword scene_id = m_api->GetEntity(((MESSAGE_CURSOR *)pData)->payload.word.word1);
                m_items[m_count] = scene_id;
                ++m_count;
                break;
            }
            case 2:
            {
                dword scene_id = m_api->GetEntity(((MESSAGE_CURSOR *)pData)->payload.word.word1);
                for (long i = 0; i < m_count; ++i)
                {
                    if (m_items[i] == scene_id)
                    {
                        --m_count;
                        m_items[i] = m_items[m_count];
                        break;
                    }
                }
                break;
            }
        }
    }
    return 1;
}

// Hook smoke test: the pre-commit report refresh must cover TOUCH.
