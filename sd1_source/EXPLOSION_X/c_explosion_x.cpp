#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include "EXPLOSION_X.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new EXPLOSION_X;
}

EXPLOSION_X_MANAGER g_manager;
EXPLOSION_X_REGISTRY g_registry;

BOOL EXPLOSION_X::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    if (!g_registry.EnsureTextures(m_api))
        return 0;

    m_flags = 0x11;
    return 1;
}

long EXPLOSION_X::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        EXPLOSION_X_MSG *msg = (EXPLOSION_X_MSG *)pData;
        CVECTOR origin = msg->pos;

        if (((MESSAGE_CURSOR *)pData)->payload.word.firstWord != 0x0C)
            return 0;

        dword index = 0;
        dword groupCount = m_groupCount;
        EXPLOSION_X_GROUP **groups = 0;
        if (groupCount > 0)
            groups = m_groups;
        for (;;)
        {
            if (index >= groupCount)
            {
                EXPLOSION_X_GROUP *created = new EXPLOSION_X_GROUP;
                if (!created)
                {
                    return 0;
                }

                EXPLOSION_X_GROUP **grown =
                    (EXPLOSION_X_GROUP **)realloc(m_groups, (m_groupCount + 1) * sizeof(EXPLOSION_X_GROUP *));
                if (!grown)
                {
                    delete created;
                    return 0;
                }

                ++m_groupCount;
                m_groups = grown;
                groups = m_groups;
                groups[index] = created;
                break;
            }

            if (groups[index]->m_active == 0)
                break;

            ++index;
        }

        groups[index]->Activate(m_api, &g_registry, &origin);
    }
    return 1;
}

long EXPLOSION_X::Execute(dword delta)
{
    for (dword i = 0; i < m_groupCount; ++i)
        m_groups[i]->Update((float)delta * 0.001f);
    g_manager.Update((float)delta * 0.001f);
    return 0;
}

long EXPLOSION_X::Realize(dword, long)
{

    for (dword i = 0; i < m_groupCount; ++i)
        m_groups[i]->Draw();
    g_manager.Render(m_service);
    return 0;
}
