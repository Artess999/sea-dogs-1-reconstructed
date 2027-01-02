#include <windows.h>
#include "cvector.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE2.h"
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
    return new FIRE2;
}

BOOL FIRE2::Init(void *api)
{
    char textureName[MAX_PATH];
    bool variant;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x13;

    if ((float)rand() * (1.0f / 32767.0f) > 0.5f)
        variant = 0;
    else
        variant = 1;
    wsprintf(textureName, "svecha%d.cff", variant);

    m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, textureName);
    if (m_handle < 0)
    {
        return 0;
    }
    m_radius = m_service->GetBounds(m_handle, m_boundsB.v, m_boundsA.v);
    memset(&unk_128, 0, sizeof(unk_128));

    m_texture[0] = m_service->LoadTextureResource((dword) "fire3.tf");
    if (m_texture[0] == INVALID_TEXTURE)
        return 0;

    m_texture[1] = m_service->LoadTextureResource((dword) "fire4.tf");
    if (m_texture[1] == INVALID_TEXTURE)
        return 0;

    m_height = 0.07f;
    m_textureSelector = 0;
    m_ready = 0;
    m_time = 0;
    m_generation = 0;
    m_frame = 0;
    return 1;
}

long FIRE2::Realize(dword, long)
{

    CVECTOR pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_height;
    pos.z = m_pos.z;

    m_service->RenderCoreItem(m_id);

    if (!m_ready)
        return -1;

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    m_service->DrawGridSprite(pos.x, pos.y, pos.z, 0.05f, m_texture[m_textureSelector], 1.0f, 4, 4, m_frame);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long FIRE2::ProcessMessage(LPBYTE pData)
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
        m_pos.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.z = cursor.PeekFloat();
        cursor.SkipWords(1);

        m_dir.x = 0.0f;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;

        long frameCount = m_service->GetFrameCount(m_handle);

        for (long i = 0; i < frameCount; ++i)
        {
            void *vertexData;
            void *triangleData;
            GeometryGroup *group =
                (GeometryGroup *)m_service->GetTrack((dword)&vertexData, (dword)&triangleData, m_handle, i);
            if (!group)
            {
                continue;
            }

            if (strcmp(group->m_name, "up") == 0)
            {
                m_height = group->m_center.y + 0.025f;
                break;
            }
        }
        m_ready = 1;
    }
    return 1;
}

long FIRE2::Execute(dword delta)
{
    if (!m_ready)
        return -1;

    m_time += (long)delta;

    if (m_time >= 100)
    {
        m_time = 0;

        if (++m_frame >= 16)
        {
            m_frame = 0;

            if (++m_generation >= 16)
            {
                m_generation = 0;
                m_textureSelector = 1;
                return 0;
            }

            if (m_textureSelector)
                m_textureSelector = 0;
        }
    }
    return 1;
}
