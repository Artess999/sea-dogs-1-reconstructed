#include <windows.h>
#include <string.h>
#include "ITEM.h"
#include "message_cursor.h"

BOOL ITEM::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x10;
    m_elapsedTime = 0.0f;
    return 1;
}

long ITEM::Execute(dword delta)
{
    m_elapsedTime += (float)delta * 0.001f;
    return 1;
}

long ITEM::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    const char *names[19] = {"inv_gold.cff",
                             0,
                             0,
                             0,
                             0,
                             0,
                             0,
                             "inv_box.cff",
                             "inv_box.cff",
                             "inv_bochka.cff",
                             "inv_linen.cff",
                             "inv_bochka.cff",
                             "inv_box.cff",
                             "inv_linen.cff",
                             "inv_box.cff",
                             "inv_linen.cff",
                             "inv_box.cff",
                             "inv_linen.cff",
                             "inv_box.cff"};

    switch (((MESSAGE_CURSOR *)pData)->head.type)
    {
        case MSG_ENGINE_SET_DATA:
        {
            m_itemIndex = cursor.PeekWord();
            cursor.SkipWords(1);
            m_itemAmount = cursor.PeekWord();
            cursor.SkipWords(1);

            m_fallHandle = (long)m_api->CreateEntityDefault("fall", 2, 0);
            GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_fallHandle);
            if (!node)
                return 1;

            node->m_bits[0] = cursor.PeekWord();
            cursor.SkipWords(1);
            node->m_bits[1] = cursor.PeekWord();
            cursor.SkipWords(1);
            node->m_bits[2] = cursor.PeekWord();
            cursor.SkipWords(1);

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, node->m_id, 0, "lfffffff", 2, cursor.PeekFloat(0),
                                          cursor.PeekFloat(1), cursor.PeekFloat(2), cursor.PeekFloat(3),
                                          cursor.PeekFloat(4), cursor.PeekFloat(5), 0.5);

            m_handle = (long)m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, (const char *)names[m_itemIndex]);
            if (m_handle == -1)
                return 1;

            m_api->LinkEntity(m_id, node->m_id);
            m_flags |= 0x802;

            m_radius = m_service->GetBounds(m_handle, m_boundsB.v, m_boundsA.v);

            node->m_boundsB = m_boundsB;
            node->m_boundsA = m_boundsA;
        }
        break;

        case MSG_ENGINE_EVENT:
        {
            dword *itemIndexOut = (dword *)cursor.PeekPointer(0);
            dword *itemAmountOut = (dword *)cursor.PeekPointer(1);
            *itemIndexOut = m_itemIndex;
            *itemAmountOut = m_itemAmount;
        }
        break;
    }
    return 1;
}
