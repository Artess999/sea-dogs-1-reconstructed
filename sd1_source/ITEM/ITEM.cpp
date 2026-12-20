#include <windows.h>
#include <string.h>
#include "ITEM.h"
#include "message_cursor.h"

dword ITEM::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x10;
    m_elapsedTime = 0.0f;
    return 1;
}

dword ITEM::Execute(dword delta)
{
    m_elapsedTime += (float)delta * 0.001f;
    return 1;
}

dword ITEM::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    ITEM_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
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
        case 0x0E:
        {
            m_itemIndex = *cursor.words++;
            unk_15C = *cursor.words++;

            m_fallHandle = (long)m_api->v35("fall", 2, 0);
            ITEM_NODE *node = (ITEM_NODE *)m_api->v40(m_fallHandle);
            if (!node)
                return 1;

            node->m_position[0] = *cursor.words++;
            node->m_position[1] = *cursor.words++;
            node->m_position[2] = *cursor.words++;

            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, node->m_id, 0, "lfffffff", 2, cursor.floats[0], cursor.floats[1],
                                   cursor.floats[2], cursor.floats[3], cursor.floats[4], cursor.floats[5], 0.5);

            m_handle = (long)m_api->v06(1, (void *)names[m_itemIndex]);
            if (m_handle == -1)
                return 1;

            m_api->v81(m_id, node->m_id);
            m_flags |= 0x802;

            m_radius = (float)m_service->GetBounds(reinterpret_cast<const float &>(m_handle),
                                                   PointerBitsToFloat(m_boundsB.f), PointerBitsToFloat(m_boundsA.f));

            node->m_boundsB = m_boundsB;
            node->m_boundsA = m_boundsA;
        }
        break;

        case 0x15:
        {
            dword *itemIndexOut = cursor.pointers[0];
            dword *unknownOut = cursor.pointers[1];
            *itemIndexOut = m_itemIndex;
            *unknownOut = unk_15C;
        }
        break;
    }
    return 1;
}
