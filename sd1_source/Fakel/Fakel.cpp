#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include "Fakel.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(&m_pos, 0, sizeof(m_pos) + sizeof(m_dir));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_VECTOR_COMPONENT_COUNT)
    {
        return 0;
    }
    m_pos.v[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FAKEL;
}

BOOL FAKEL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    m_texture = m_service->LoadTextureResource((dword) "fire1.tf");
    if (m_texture == INVALID_TEXTURE)
        return 0;

    m_verticalOffset = 0.07f;
    unk_158 = 0;
    m_active = 0;
    m_time = 0;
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

long FAKEL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_pos.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_dir.x = 0.0f;
        m_pos.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.z = cursor.PeekFloat();
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;
        m_verticalOffset = 0.07f;
        m_active = 1;
    }
    return 1;
}

long FAKEL::Execute(dword delta)
{
    if (!m_active)
        return -1;

    m_time += delta;
    if (m_time >= 0x64)
    {
        m_frame++;
        m_time = 0;
        if (m_frame >= 0x10)
            m_frame = 0;
    }
    return 1;
}
