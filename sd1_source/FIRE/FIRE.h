#ifndef _FIRE_H_
#define _FIRE_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// FIRE.dll: a particle fire. Object 0x880: the shared 0x158 base prefix, a
// 50-entry emitter array at +0x170 (stride 0x24), the api at +0x878 and the
// service at +0x87C. The factory takes no argument (the export is
// ?CreateEntity@@YAPAVEntity@@XZ, not the PAD form the other modules use).
struct FIRE_VEC3
{
    float x;
    float y;
    float z;
};

// One emitter: position +0x00, two parameters +0x0C/+0x10, life +0x14.
struct FIRE_PARTICLE
{
    FIRE_VEC3 pos;     // +0x00 .. +0x0B
    dword kind;        // +0x0C (init 1)
    dword mode;        // +0x10 (init 2)
    float life;        // +0x14 (init 2.0f)
    float pad18;       // +0x18
    float pad1C;       // +0x1C
    float pad20;       // +0x20
};

// The engine node a fire is attached to: the angles at +0x104 and the
// translation at +0xB4 that ProcessMessage rotates the position through.
struct FIRE_NODE
{
    char  pad0[0xB4];      // +0x000
    float x, y, z;         // +0x0B4
    char  pad1[0x104 - 0xC0];
    float ax, ay, az;      // +0x104
};

class FIRE_BASE : public Entity
{
public:
    FIRE_BASE();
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
    char  pad0[0x04];      // +0x01C .. +0x01F
    dword m_20;            // +0x020
    char  pad1[0x10];      // +0x024 .. +0x033
    long  m_34;            // +0x034
    char  pad2[0x4C];      // +0x038 .. +0x083
    char  m_84[0x40];      // +0x084 .. +0x0C3
    char  pad3[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    FIRE_VEC3 m_pos;       // +0x140 .. +0x14B
    FIRE_VEC3 m_dir;       // +0x14C .. +0x157
};

class FIRE : public FIRE_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    char  m_pad158[0x10];  // +0x158 .. +0x167
    long  m_timer;         // +0x168
    float m_16C;           // +0x16C
    FIRE_PARTICLE m_particles[50];  // +0x170 .. +0x877
    VAPI * m_api;          // +0x878
    SERVICE * m_service;   // +0x87C
};

#endif
