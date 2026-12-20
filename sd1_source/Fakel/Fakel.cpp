#include <windows.h>
#include "vec3.h"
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

dword FAKEL_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_pos.bits[0] = value0;
    m_pos.bits[1] = value1;
    m_pos.bits[2] = value2;
    m_dir.bits[0] = value3;
    m_dir.bits[1] = value4;
    m_dir.bits[2] = value5;
    return 1;
}

dword FAKEL_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword FAKEL_BASE::Realize(dword, dword)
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

dword FAKEL::Realize(dword, dword)
{

    if (!m_active)
        return -1;

    VEC3_UNION pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_verticalOffset;
    pos.z = m_pos.z;

    m_service->SetRenderState(0x0F, 0);
    m_service->SetRenderState(0x1B, 1);
    m_service->SetRenderState(0x13, 0x0A);
    m_service->SetRenderState(0x14, 2);
    m_service->SetRenderState(0x0E, 0);
    m_service->DrawGridSprite(pos.x, reinterpret_cast<dword &>(pos.y), pos.z, 0.2f, (dword)m_texture, 1.0f, 4, 4,
                              (dword)m_frame);
    m_service->SetRenderState(0x0E, 1);
    m_service->SetRenderState(0x1B, 0);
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
