#ifndef _ITEM_H_
#define _ITEM_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
// the two 3-float blocks at +0x110/+0x11C and the 3-dword position block at
// +0x140 that ProcessMessage writes.
struct ITEM_NODE
{
    char pad_000[0x04];    // +0x00 .. +0x03
    dword m_id;            // +0x04
    char pad_008[0x108];   // +0x08 .. +0x10F
    CVECTOR m_boundsA;     // +0x110 .. +0x11B
    CVECTOR m_boundsB;     // +0x11C .. +0x127
    char pad_128[0x18];    // +0x128 .. +0x13F
    dword m_position[3];   // +0x140 .. +0x14B
};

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
