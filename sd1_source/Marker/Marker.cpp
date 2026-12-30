#include <windows.h>
#include "Marker.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new MARKER;
}

MARKER::MARKER()
{
}

MARKER::~MARKER()
{
}

BOOL MARKER::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(((VAPI *)api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    for (dword entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
    {
        m_entries[entryIndex].m_api = m_api;
        m_entries[entryIndex].m_service = m_service;
    }

    m_flags |= 1;
    return 1;
}

long MARKER::ProcessMessage(LPBYTE pData)
{
    int entryIndex;

    if (((MESSAGE_CURSOR *)pData)->head.type == MSG_ENGINE_SET_DATA)
    {
        pData = (LPBYTE) & ((MESSAGE_CURSOR *)pData)->payload;
        dword targetId = ((MESSAGE_PAYLOAD_WORD *)pData)->word0;
        char spawnFlag = (char)((MESSAGE_PAYLOAD_WORD *)pData)->word1;

        if (spawnFlag)
        {
            for (entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
                m_entries[entryIndex].Kill();

            for (entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
                if (targetId == m_entries[entryIndex].m_target)
                {
                    m_entries[entryIndex].Spawn(targetId);
                    return 0;
                }

            for (entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
                if (m_entries[entryIndex].m_dead)
                {
                    m_entries[entryIndex].Spawn(targetId);
                    return 0;
                }
        }
        else if (targetId != -1)
        {
            for (entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
                if (targetId == m_entries[entryIndex].m_target)
                    m_entries[entryIndex].Kill();
        }
        else
        {
            for (entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
                m_entries[entryIndex].Kill();
        }
    }
    return 0;
}

long MARKER::Realize(dword deltaMs, long mode)
{
    if (mode != 0)
        return 0;

    float step = (float)deltaMs * 0.001f;

    m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATEALPHA);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_SRCALPHA);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCALPHA);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (dword entryIndex = 0; entryIndex < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++entryIndex)
        m_entries[entryIndex].Realize(step);

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
    return 0;
}

long MARKER::Execute(dword delta)
{
    return 0;
}
