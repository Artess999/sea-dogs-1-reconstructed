#ifndef _MAKE_LIGHT_H_
#define _MAKE_LIGHT_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Make_Light.dll: a light spawner that walks the frames of a map target and
// creates "fakel" and "fly" effects (and optionally a renderer light node)
// for every frame named "lm". Two classes as in FAKEL: the default base
// (object prefix 0x158) and the instance the factory returns (0x380).

struct MAKE_LIGHT_VEC3
{
    float x;
    float y;
    float z;
};

// The frame record SERVICE::v21 returns: position at +0x14, flags at +0x20,
// the frame name/type bytes at +0x24.
struct MAKE_LIGHT_FRAME
{
    char           pad0[0x14]; // +0x00 .. +0x13
    MAKE_LIGHT_VEC3 pos;       // +0x14 .. +0x1F
    byte           flags;      // +0x20
    char           pad1[3];    // +0x21 .. +0x23
    char           name[0x30]; // +0x24 .. +0x53
};

// The light node SERVICE::v40 resolves a v38 handle to.
struct MAKE_LIGHT_NODE
{
    char           pad0[0x0C];  // +0x00 .. +0x0B
    MAKE_LIGHT_VEC3 pos;        // +0x0C .. +0x17
    char           pad1[0x0C];  // +0x18 .. +0x23
    MAKE_LIGHT_VEC3 colour;     // +0x24 .. +0x2F
    float          m_30;        // +0x30
    float          m_34;        // +0x34
};

// One of the 64 slots: the spawned effect handle at +0 and, when the frame
// has the 'l' type, the renderer light handle at +4.
struct MAKE_LIGHT_ENTRY
{
    long effect;         // +0x00
    long light;          // +0x04
};

typedef dword (__cdecl * MAKE_LIGHT_EVENT)(void * api, dword cmd, dword target,
                                           dword id, char * fmt, ...);
#define MAKE_LIGHT_EVENT_B8(iface) (((MAKE_LIGHT_EVENT *)*(void ***)(iface))[0xB8 / 4])

// Zero-initialized event payload the destructor passes to the 0x0C event.
extern dword g_eventData;

class MAKE_LIGHT_BASE : public Entity
{
public:
    MAKE_LIGHT_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_id;            // +0x004
    dword m_8;             // +0x008
    dword m_flags;         // +0x00C
    long  m_handle;        // +0x010
    dword m_14;            // +0x014
    dword m_18;            // +0x018
    char  pad0[0x18];      // +0x01C .. +0x033
    long  m_34;            // +0x034
    char  pad1[0x4C];      // +0x038 .. +0x083
    char  m_84[0x40];      // +0x084 .. +0x0C3
    char  pad2[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    MAKE_LIGHT_VEC3 m_pos; // +0x140 .. +0x14B
    MAKE_LIGHT_VEC3 m_dir; // +0x14C .. +0x157
};

class MAKE_LIGHT : public MAKE_LIGHT_BASE
{
public:
    virtual ~MAKE_LIGHT()
    {
        for (int i = 0; i < 64; ++i)
        {
            if (m_entries[i].light >= 0)
                m_service->v39(m_entries[i].light);
            if (m_entries[i].effect >= 0)
                MAKE_LIGHT_EVENT_B8(m_api)(m_api, 0x0C, 0, m_entries[i].effect,
                                           (char *)&g_eventData);
        }
    }
    virtual dword Init(void * api);
    virtual dword ProcessMessage(MESSAGE * message);

    char  pad3[0x08];            // +0x158 .. +0x15F
    long  m_160;                 // +0x160 active flag (set by the 0x0E message)
    long  m_164;                 // +0x164 next free slot / spawned count
    char  pad4[0x0C];            // +0x168 .. +0x173
    MAKE_LIGHT_ENTRY m_entries[64]; // +0x174 .. +0x373
    VAPI  *m_api;                // +0x374
    SERVICE *m_service;          // +0x378 context 2
    SERVICE *m_service2;         // +0x37C context 3
};

#endif
