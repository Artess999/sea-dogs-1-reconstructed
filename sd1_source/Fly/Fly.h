#ifndef _FLY_H_
#define _FLY_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Typed cursor over the 0x0E payload starting at message->reserved: the fly
// position.
// FLY.dll: a swarm of 32 particles circling a target node. Same two-class frame
// as FAKEL: the default base (the nine Entity slots plus the two value setters,
// object prefix 0x158) and the instance the factory returns (overrides Init,
// Realize, f4 and ProcessMessage, object 0x47C).

// One particle (0x18): the current position and the three phase coefficients
// the Realize pass multiplies by the elapsed time.
struct FLY_PARTICLE
{
    float x, y, z;      // +0x00 .. +0x0B
    float phaseCoeff0;  // +0x0C
    float phaseCoeff1;  // +0x10
    float phaseCoeff2;  // +0x14
};

// The node the target id resolves to: the position at +0x18 is the swarm
// centre the distance test uses.
struct FLY_NODE
{
    char pad_000[0x18];
    CVECTOR pos;  // +0x18 .. +0x23
};

class FLY : public GAME_ENTITY
{
public:
    virtual ~FLY()
    {
        if (m_count > 0)
            m_particleService->ControlSound((dword)m_count, 0);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char m_drawAllowed;            // +0x158 byte "draw allowed" flag
    long m_texture;                // +0x15C
    long m_count;                  // +0x160 particle count (-1 = not spawned)
    long m_elapsedTime;            // +0x164 elapsed ms
    float m_distanceSquared;       // +0x168 squared distance to the node
    FLY_PARTICLE m_particles[32];  // +0x16C .. +0x46B
    VAPI *m_api;                   // +0x46C
    SERVICE *m_service;            // +0x470 the drawing service
    SOUND_API *m_particleService;  // +0x474 the particle service
    FLY_NODE *m_node;              // +0x478
};

#endif
