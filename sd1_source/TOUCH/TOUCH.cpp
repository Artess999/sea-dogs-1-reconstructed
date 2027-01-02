#include <windows.h>
#include "TOUCH.h"
#include "ship_entity.h"
#include "message_cursor.h"
#include "game_codes.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TOUCH;
}

BOOL TOUCH::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 0xF, 0x10);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 0xF, 0x10);
    m_count = 0;
    return 1;
}

long TOUCH::Execute(dword delta)
{
    float step = (float)delta * 0.001f;

    for (long i = 0; i < m_count; ++i)
    {
        SHIP *scene = (SHIP *)m_items[i];
        scene->OnWave(step);
    }

    for (long j = 0; j < m_count; ++j)
    {
        SHIP *scene = (SHIP *)m_items[j];
        float *dst = scene->m_value;
        const float *src = &scene->m_state.m_pos.x;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        SERVICE *service = m_service;
        dst[5] = src[5];
        service->UpdateEntityTransform(scene->m_id);
    }
    return 1;
}

long TOUCH::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;

    dword type = msg.type;
    dword command = msg.command;

    if (type == MSG_ENGINE_EVENT)
    {
        switch (command)
        {
            case ENGINE_EVENT_ENTITY_CREATED:
            {
                if (m_count >= TOUCH_ITEM_COUNT)
                {
                    break;
                }
                dword scene_id = m_api->GetEntity(((MESSAGE_CURSOR *)pData)->payload.word.secondWord);
                m_items[m_count] = scene_id;
                ++m_count;
                break;
            }
            case ENGINE_EVENT_ENTITY_DELETED:
            {
                dword scene_id = m_api->GetEntity(((MESSAGE_CURSOR *)pData)->payload.word.secondWord);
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
