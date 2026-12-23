#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include "Fakel.h"
#include "message_cursor.h"

FAKEL_BASE::FAKEL_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FAKEL_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FAKEL_BASE::Execute(dword delta)
{
    return 0;
}

dword FAKEL_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FAKEL_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_pos.x = value0;
    m_pos.y = value1;
    m_pos.z = value2;
    m_dir.x = value3;
    m_dir.y = value4;
    m_dir.z = value5;
    return 1;
}

dword FAKEL_BASE::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long FAKEL_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FAKEL;
}

dword FAKEL::Init(void *api)
{
    m_api = api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    m_texture = m_service->LoadTextureResource((dword) "fire1.tf");
    if (m_texture == -1)
        return 0;

    m_verticalOffset = 0.07f;
    unk_158 = 0;
    m_active = 0;
    m_clock = 0;
    m_frame = 0;

    long frameIndex = 16 * rand() / 0x7FFF;

    m_frame = frameIndex;
    if (frameIndex > 15)
        m_frame = 15;
    return 1;
}

long FAKEL::Realize(dword, long)
{

    if (!m_active)
        return -1;

    CVECTOR pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_verticalOffset;
    pos.z = m_pos.z;

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_service->DrawGridSprite(pos.x, pos.y, pos.z, 0.2f, (dword)m_texture, 1.0f, 4, 4, (dword)m_frame);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

dword FAKEL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    FAKEL_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    if (head.type == 0x0E)
    {
        m_pos.x = *cursor.floats++;
        m_dir.x = 0.0f;
        m_pos.y = *cursor.floats++;
        m_pos.z = *cursor.floats;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;
        m_verticalOffset = 0.07f;
        m_active = 1;
    }
    return 1;
}

dword FAKEL::Execute(dword delta)
{
    if (!m_active)
        return -1;

    m_clock += delta;
    if (m_clock >= 0x64)
    {
        m_frame++;
        m_clock = 0;
        if (m_frame >= 0x10)
            m_frame = 0;
    }
    return 1;
}
