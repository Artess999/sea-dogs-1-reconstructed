#ifndef _FLY_H_
#define _FLY_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the 0x0E payload starting at message->reserved: the fly
// position.
union FLY_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FLY.dll: a swarm of 32 particles circling a target node. Same two-class frame
// as FAKEL: the default base (the nine Entity slots plus the two value setters,
// object prefix 0x158) and the instance the factory returns (overrides Init,
// Realize, f4 and ProcessMessage, object 0x47C).

// One particle (0x18): the current position and the three phase coefficients
// the Realize pass multiplies by the elapsed time.
struct FLY_PARTICLE
{
    float x, y, z;      // +0x00 .. +0x0B
    float c0, c1, c2;   // +0x0C .. +0x17
};

// The node the target id resolves to: the position at +0x18 is the swarm
// centre the distance test uses.
struct FLY_VEC3
{
    FLY_VEC3() {}
    FLY_VEC3(float ax, float ay, float az)
    {
        x = ax;
        y = ay;
        z = az;
    }

    union
    {
        struct { float x, y, z; };
        float f[3];
        dword bits[3];
    };
};

struct FLY_NODE
{
    char      pad0[0x18];
    FLY_VEC3  pos;      // +0x18 .. +0x23
};

class FLY_BASE : public Entity
{
public:
    FLY_BASE();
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
    union
    {
        struct
        {
            float m_pos[3];        // +0x140 .. +0x14B
            float m_dir[3];        // +0x14C .. +0x157
        };
        float m_value[6];
        dword m_bits[6];
    };
};

class FLY : public FLY_BASE
{
public:
    virtual ~FLY() { if (m_count > 0) m_particles_api->v03((dword)m_count, 0); }
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    char  m_158;               // +0x158 byte "draw allowed" flag
    long  m_texture;           // +0x15C
    long  m_count;             // +0x160 particle count (-1 = not spawned)
    long  m_time;              // +0x164 elapsed ms
    float m_dist2;             // +0x168 squared distance to the node
    FLY_PARTICLE m_particles[32]; // +0x16C .. +0x46B
    VAPI * m_api;              // +0x46C
    SERVICE * m_service;       // +0x470 the drawing service
    SERVICE * m_particles_api; // +0x474 the particle service
    FLY_NODE * m_node;         // +0x478
};

#endif
