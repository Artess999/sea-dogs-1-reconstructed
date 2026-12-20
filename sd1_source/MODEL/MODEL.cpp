#include <windows.h>
#include "MODEL.h"
#include "message_cursor.h"

MODEL_BASE::MODEL_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword MODEL_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword MODEL_BASE::SetAllValues(dword posX, dword posY, dword posZ, dword dirX, dword dirY, dword dirZ)
{
    m_pos.bits[0] = posX;
    m_pos.bits[1] = posY;
    m_pos.bits[2] = posZ;
    m_dir.bits[0] = dirX;
    m_dir.bits[1] = dirY;
    m_dir.bits[2] = dirZ;
    return 1;
}

dword MODEL_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword MODEL_BASE::Execute(dword delta)
{
    return 0;
}

dword MODEL_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword MODEL_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new MODEL;
}

dword MODEL::Init(void *api)
{
    m_api = api;
    if (!api)
        return 0;

    if (!(m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2)))
        return 0;

    m_flags |= 0x18;
    return 1;
}

dword MODEL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MODEL_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case 0x1A:
        {
            cursor.words += 2;

            if (m_handle >= 0)
            {
                ((VAPI *)m_api)->ReleaseGeometryRecord(m_handle);
                m_handle = -1;
                m_flags &= ~2;
            }

            if ((m_handle = ((VAPI *)m_api)->LoadResourceByName(1, (const char *)cursor.words)) >= 0)
            {
                m_flags |= 2;
                m_radius = m_service->GetBounds(reinterpret_cast<const float &>(m_handle),
                                                PointerBitsToFloat(m_boundsB), PointerBitsToFloat(m_boundsA));
                memset(unk_128, 0, 0x0C);
                return 0;
            }
            return (dword)-1;
        }
        case 0x1B:
        {
            cursor.words += 1;
            m_pos.x = cursor.floats[0];
            m_pos.y = cursor.floats[1];
            m_pos.z = cursor.floats[2];

            cursor.words += 4;
            m_dir.x = cursor.floats[0];
            m_dir.y = cursor.floats[1];
            m_dir.z = cursor.floats[2];
            return 0;
        }
        default:
        {
            if (m_targetId < 0)
                return 0;

            Entity *targetEntity = (Entity *)((VAPI *)m_api)->GetEntity(m_targetId);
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
    m_api = (void *)state;
    return 0;
}
