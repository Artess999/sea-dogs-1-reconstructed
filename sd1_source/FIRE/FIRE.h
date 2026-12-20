#ifndef _FIRE_H_
#define _FIRE_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// node id followed by the spawn position.
union FIRE_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// The vapi command table: slot 0xB4 is called cdecl with the api as its first
// argument, the shape the WS modules use too.

// FIRE.dll: a particle fire. Object 0x880: the shared 0x158 base prefix, a
// 50-entry emitter array at +0x170 (stride 0x24), the api at +0x878 and the
// service at +0x87C. The factory takes no argument (the export is
// ?CreateEntity@@YAPAVEntity@@XZ, not the PAD form the other modules use).
// draw and update passes test (below 1.0 means alive) and the velocity.
struct FIRE_PARTICLE
{
    VEC3_UNION pos;       // +0x00 .. +0x0B
    dword lifetime;       // +0x0C (init 1)
    dword age;            // +0x10 (init 2, zeroed on spawn)
    float lifeRatio;      // +0x14 (init 2.0f, zeroed on spawn)
    VEC3_UNION velocity;  // +0x18 .. +0x23
};

// The engine node a fire is attached to: the angles at +0x104 and the
// translation at +0xB4 that ProcessMessage rotates the position through.
struct FIRE_NODE
{
    char pad_000[0xB4];            // +0x000 .. +0x0B3
    float posX, posY, posZ;        // +0x0B4 .. +0x0BF
    char pad_0C0[0x104 - 0xC0];    // +0x0C0 .. +0x103
    float angleX, angleY, angleZ;  // +0x104 .. +0x10F
};

class FIRE_BASE : public Entity
{
public:
    FIRE_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018
    char pad_01C[0x04];   // +0x01C .. +0x01F
    dword m_ownerId;      // +0x020 node id from the message
    char pad_024[0x10];   // +0x024 .. +0x033
    long unk_34;          // +0x034
    char pad_038[0x4C];   // +0x038 .. +0x083
    char m_matrix[0x30];  // +0x084 .. +0x0B3
    float m_origin[3];    // +0x0B4 .. +0x0BF (the emitter origin)
    char unk_C0[4];       // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    float m_boundsA[3];   // +0x110 .. +0x11B
    float m_boundsB[3];   // +0x11C .. +0x127
    float unk_128[3];     // +0x128 .. +0x133
    float m_radius;       // +0x134
    dword unk_138;        // +0x138
    dword unk_13C;        // +0x13C
    VEC3_UNION m_pos;     // +0x140 .. +0x14B
    VEC3_UNION m_dir;     // +0x14C .. +0x157
};

class FIRE : public FIRE_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    char pad_158[0x10];             // +0x158 .. +0x167
    long m_timer;                   // +0x168
    float m_spawnFraction;          // +0x16C
    FIRE_PARTICLE m_particles[50];  // +0x170 .. +0x877
    VAPI *m_api;                    // +0x878
    SERVICE *m_service;             // +0x87C
};

#endif
