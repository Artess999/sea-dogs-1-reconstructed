#ifndef _ITEM_H_
#define _ITEM_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union ITEM_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
    dword **pointers;
};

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

class ITEM_BASE : public Entity
{
public:
    ITEM_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ);

    dword m_id;            // +0x004
    dword unk_08;          // +0x008
    dword m_flags;         // +0x00C
    long m_handle;         // +0x010
    dword unk_14;          // +0x014
    dword m_active;        // +0x018
    char pad_01C[0x04];    // +0x01C .. +0x01F
    dword unk_20;          // +0x020
    char pad_024[0x10];    // +0x024 .. +0x033
    long unk_34;           // +0x034
    char pad_038[0x4C];    // +0x038 .. +0x083
    char unk_084[0x30];    // +0x084 .. +0x0B3
    float unk_0B4[3];      // +0x0B4 .. +0x0BF
    char unk_0C0[4];       // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];    // +0x0C4 .. +0x103
    dword unk_104[3];      // +0x104 .. +0x10F
    CVECTOR m_boundsA;     // +0x110 .. +0x11B
    CVECTOR m_boundsB;     // +0x11C .. +0x127
    float unk_128[3];      // +0x128 .. +0x133
    float m_radius;        // +0x134
    dword unk_138;         // +0x138
    dword unk_13C;         // +0x13C
    CVECTOR m_pos;         // +0x140 .. +0x14B
    CVECTOR m_dir;         // +0x14C .. +0x157
};

class ITEM : public ITEM_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pData);

    virtual ~ITEM()
    {
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, m_fallHandle, 0);
    }

    dword m_itemIndex;    // +0x158 item selector
    dword unk_15C;        // +0x15C
    float m_elapsedTime;  // +0x160 time accumulator
    long m_fallHandle;    // +0x164 "fall" entity handle
    VAPI *m_api;         // +0x168
    SERVICE *m_service;  // +0x16C
};

#endif
