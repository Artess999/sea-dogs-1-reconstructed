#include <windows.h>
#include "MODEL.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(&m_pos, 0, sizeof(m_pos) + sizeof(m_dir));
    m_flags = 0;
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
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

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new MODEL;
}

BOOL MODEL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
    {
        return 0;
    }

    m_flags |= 0x18;
    return 1;
}

long MODEL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case MSG_MODEL_LOAD:
        {
            cursor.SkipWords(2);

            if (m_handle >= 0)
            {
                m_api->ReleaseGeometryRecord(m_handle);
                m_handle = -1;
                m_flags &= ~2;
            }

            m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, cursor.PeekText());
            if (m_handle >= 0)
            {
                m_flags |= 2;
                m_radius = m_service->GetBounds(m_handle, m_boundsB.v, m_boundsA.v);
                memset(&unk_128, 0, sizeof(unk_128));
                return 0;
            }
            return -1;
        }
        case MSG_MODEL_SET_TRANSFORM:
        {
            cursor.SkipWords(1);
            m_pos.x = cursor.PeekFloat(0);
            m_pos.y = cursor.PeekFloat(1);
            m_pos.z = cursor.PeekFloat(2);

            cursor.SkipWords(4);
            m_dir.x = cursor.PeekFloat(0);
            m_dir.y = cursor.PeekFloat(1);
            m_dir.z = cursor.PeekFloat(2);
            return 0;
        }
        default:
        {
            if (m_linkId < 0)
                return 0;

            Entity *targetEntity = (Entity *)m_api->GetEntity(m_linkId);
            if (!targetEntity)
                return 0;

            dword entityId = m_id;
            ((MESSAGE_CURSOR *)pData)->head.source = entityId;
            ((MESSAGE_CURSOR *)pData)->head.command = entityId;
            targetEntity->ProcessMessage(pData);
            return 0;
        }
    }
}

dword MODEL::CreateState(dword state, dword mode)
{
    m_api = (VAPI *)state;
    return 0;
}
