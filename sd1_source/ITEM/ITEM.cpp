#include <windows.h>
#include <string.h>
#include "ITEM.h"

dword ITEM::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_service)
        return 0;

    m_flags = 0x10;
    m_160 = 0.0f;
    return 1;
}

dword ITEM::Realize(dword delta)
{
    m_160 += (float)delta * 0.001f;
    return 1;
}

dword ITEM::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    const char * names[19] = {
        "inv_gold.cff", 0, 0, 0, 0, 0, 0,
        "inv_box.cff", "inv_box.cff", "inv_bochka.cff", "inv_linen.cff",
        "inv_bochka.cff", "inv_box.cff", "inv_linen.cff", "inv_box.cff",
        "inv_linen.cff", "inv_box.cff", "inv_linen.cff", "inv_box.cff"
    };

    switch (message->head.type)
    {
    case 0x0E:
    {
        ITEM_MESSAGE_0E * payload =
            (ITEM_MESSAGE_0E *)&message->reserved;
        m_158 = payload->m_158;
        m_15C = payload->m_15C;

        m_164 = (long)m_api->v35("fall", 2, 0);
        ITEM_NODE * node = (ITEM_NODE *)m_api->v40(m_164);
        if (!node)
            return 1;

        node->m_140[0] = payload->m_140[0];
        node->m_140[1] = payload->m_140[1];
        node->m_140[2] = payload->m_140[2];

        (VAPI_EVENT_OF(m_api))(m_api, 0x0E, node->m_04, 0, "lfffffff", 2,
                               payload->values[0], payload->values[1],
                               payload->values[2], payload->values[3],
                               payload->values[4], payload->values[5], 0.5);

        m_handle = (long)m_api->v06(1, (void *)names[m_158]);
        if (m_handle == -1)
            return 1;

        m_api->v81(m_id, node->m_04);
        m_flags |= 0x802;

        m_134 = (float)m_service->v19(m_handle, m_11C.f, m_110.f);

        node->m_11C = m_11C;
        node->m_110 = m_110;
    }
    break;

    case 0x15:
    {
        ITEM_MESSAGE_15 * payload =
            (ITEM_MESSAGE_15 *)&message->reserved;
        dword * out0 = payload->out0;
        dword * out1 = payload->out1;
        *out0 = m_158;
        *out1 = m_15C;
    }
    break;
    }
    return 1;
}
