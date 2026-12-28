#ifndef _ITEM_H_
#define _ITEM_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// vapi slot 0xB4/0xB8 take the interface pointer as their first stack argument
// and a printf-style format; they are reached through the interface's table.

class ITEM : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    virtual ~ITEM()
    {
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_fallHandle, 0);
    }

    dword m_itemIndex;    // +0x158 item selector
    dword m_itemAmount;   // +0x15C goods amount returned by message 0x15
    float m_elapsedTime;  // +0x160 time accumulator
    long m_fallHandle;    // +0x164 "fall" entity handle
    VAPI *m_api;         // +0x168
    SERVICE *m_service;  // +0x16C
};

#endif
