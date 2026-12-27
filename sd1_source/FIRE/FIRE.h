#ifndef _FIRE_H_
#define _FIRE_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// node id followed by the spawn position.
// The vapi command table: slot 0xB4 is called cdecl with the api as its first
// argument, the shape the WS modules use too.

// FIRE.dll: a particle fire. Object 0x880: the shared 0x158 base prefix, a
// 50-entry emitter array at +0x170 (stride 0x24), the api at +0x878 and the
// service at +0x87C. The factory takes no argument (the export is
// ?CreateEntity@@YAPAVEntity@@XZ, not the PAD form the other modules use).
// draw and update passes test (below 1.0 means alive) and the velocity.
struct FIRE_PARTICLE
{
    CVECTOR pos;          // +0x00 .. +0x0B
    dword lifetime;       // +0x0C (init 1)
    dword age;            // +0x10 (init 2, zeroed on spawn)
    float lifeRatio;      // +0x14 (init 2.0f, zeroed on spawn)
    CVECTOR velocity;     // +0x18 .. +0x23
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

class FIRE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char pad_158[0x10];             // +0x158 .. +0x167
    long m_timer;                   // +0x168
    float m_spawnFraction;          // +0x16C
    FIRE_PARTICLE m_particles[50];  // +0x170 .. +0x877
    VAPI *m_api;                    // +0x878
    SERVICE *m_service;             // +0x87C
};

#endif
