#ifndef _ITEM_H_
#define _ITEM_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The engine object VAPI::v40 resolves a handle to: a dword target at +0x04,
// the two 3-float blocks at +0x110/+0x11C and the 3-dword position block at
// +0x140 that ProcessMessage writes.
struct ITEM_NODE
{
    char  pad0[0x04];    // +0x00 .. +0x03
    dword m_04;          // +0x04
    char  pad1[0x108];   // +0x08 .. +0x10F
    dword m_110[3];      // +0x110 .. +0x11B
    dword m_11C[3];      // +0x11C .. +0x127
    char  pad2[0x18];    // +0x128 .. +0x13F
    dword m_140[3];      // +0x140 .. +0x14B
};

struct ITEM_VEC3
{
    float x;
    float y;
    float z;
};

// vapi slot 0xB4/0xB8 take the interface pointer as their first stack argument
// and a printf-style format; they are reached through the interface's table.
typedef dword (__cdecl * ITEM_EVENT)(void * api, dword cmd, dword target,
                                     dword id, char * fmt, ...);

#define ITEM_EVENT_B4(iface) (((ITEM_EVENT *)*(void ***)(iface))[0xB4 / 4])
#define ITEM_EVENT_B8(iface) (((ITEM_EVENT *)*(void ***)(iface))[0xB8 / 4])

class ITEM_BASE : public Entity
{
public:
    ITEM_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;            // +0x004
    dword m_8;             // +0x008
    dword m_flags;         // +0x00C
    long  m_handle;        // +0x010
    dword m_14;            // +0x014
    dword m_18;            // +0x018
    char  pad0[0x04];      // +0x01C .. +0x01F
    dword m_20;            // +0x020
    char  pad1[0x10];      // +0x024 .. +0x033
    long  m_34;            // +0x034
    char  pad2[0x4C];      // +0x038 .. +0x083
    char  m_84[0x30];      // +0x084 .. +0x0B3
    float m_B4[3];         // +0x0B4 .. +0x0BF
    char  m_C0[4];         // +0x0C0 .. +0x0C3
    char  pad3[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    ITEM_VEC3 m_pos;       // +0x140 .. +0x14B
    ITEM_VEC3 m_dir;       // +0x14C .. +0x157
};

class ITEM : public ITEM_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual ~ITEM()
    {
        (ITEM_EVENT_B4(m_api))(m_api, 0x0C, 0, m_164, 0);
    }

    dword    m_158;        // +0x158 item selector
    dword    m_15C;        // +0x15C
    float    m_160;        // +0x160 time accumulator
    long     m_164;        // +0x164 "fall" entity handle
    VAPI    *m_api;        // +0x168
    SERVICE *m_service;    // +0x16C
};

#endif
