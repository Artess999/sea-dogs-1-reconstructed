#ifndef _ITEM_H_
#define _ITEM_H_

#include "d_types.h"
#define ITEM_SPRITE_NAME_COUNT 19
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class ITEM : public GAME_ENTITY
{
public:
    ITEM();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    virtual ~ITEM()
    {
        if (m_api && m_fallHandle >= 0)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_fallHandle, 0);
        }
    }

    dword m_itemIndex;
    dword m_itemAmount;
    float m_elapsedTime;
    long m_fallHandle;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
