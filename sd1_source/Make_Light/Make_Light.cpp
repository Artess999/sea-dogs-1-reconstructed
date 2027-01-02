#include <windows.h>
#include "cvector.h"
#include <string.h>
#include "Make_Light.h"
#include "message_cursor.h"
#include "engine_views.h"

dword g_eventData;

MAKE_LIGHT::MAKE_LIGHT()
{
    m_api = 0;
    m_renderService = 0;
    m_secondaryService = 0;
    m_active = 0;
    m_entryIndex = 0;
    for (int i = 0; i < (int)(MAKE_LIGHT_ENTRY_CAPACITY); ++i)
    {
        m_entries[i].light = -1;
        m_entries[i].effect = -1;
    }
}

BOOL MAKE_LIGHT::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_secondaryService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_secondaryService)
        return 0;

    m_active = 0;
    m_entryIndex = 0;
    for (int i = 0; i < (int)(MAKE_LIGHT_ENTRY_CAPACITY); ++i)
    {
        m_entries[i].light = -1;
        m_entries[i].effect = -1;
    }
    return 1;
}

long MAKE_LIGHT::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head;
    long count;
    long i;
    long target;
    void *vertexData;
    void *triangleData;
    GeometryGroup *group;
    char frameName[MAX_PATH];

    if (!pData)
        return -1;

    head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        target = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;

        m_active = 1;
        count = m_renderService->GetFrameCount(target);

        for (i = 0; i < count; ++i)
        {
            group = (GeometryGroup *)m_renderService->GetTrack((dword)&vertexData, (dword)&triangleData, target, i);
            if (!group)
            {
                continue;
            }

            if (group->m_flags & 0x40)
                continue;

            memcpy(frameName, group->m_name, sizeof("lm"));
            frameName[2] = 0;

            if (strcmp(frameName, "lm") == 0)
            {
                m_entries[m_entryIndex].effect = m_api->CreateEntityDefault("fakel", 0x27, 0);
                VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_entries[m_entryIndex].effect, 0, "fff",
                                            group->m_center.x, group->m_center.y, group->m_center.z);

                if (group->m_name[2] == 'l')
                {
                    m_entries[m_entryIndex].light = m_renderService->AddLight();
                    if (m_entries[m_entryIndex].light >= 0)
                    {
                        RENDER_NODE *node = (RENDER_NODE *)m_renderService->GetLight(m_entries[m_entryIndex].light);
                        if (node)
                        {
                            node->m_exponent = 1.8f;
                            node->m_scale = 0.3f;
                            node->pos = group->m_center;

                            CVECTOR colour;
                            colour.x = 0.9f;
                            colour.y = 0.36f;
                            colour.z = 0.1f;
                            node->color = colour;
                        }
                    }
                }

                if (group->m_name[3] == 'x')
                {
                    m_entryIndex++;
                    if (m_entryIndex >= MAKE_LIGHT_ENTRY_CAPACITY)
                        return 0;

                    m_entries[m_entryIndex].effect = m_api->CreateEntityDefault("fly", 0x27, 0);
                    VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_entries[m_entryIndex].effect, 0, "fff",
                                                group->m_center.x, group->m_center.y, group->m_center.z);
                }

                m_entryIndex++;
                if (m_entryIndex >= MAKE_LIGHT_ENTRY_CAPACITY)
                    return 0;
            }
        }
    }
    return 1;
}
