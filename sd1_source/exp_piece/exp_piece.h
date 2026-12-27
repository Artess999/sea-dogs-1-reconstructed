#ifndef _EXP_PIECE_H_
#define _EXP_PIECE_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the 0x0E payload starting at message->reserved.
// The vapi event entries (0xB4/0xB8/0xBC) take the interface pointer as their
// first stack argument and a printf-style format.

// Engine "fire" entity returned by v40(sourceEffectId); only the owner id and
// the position/rotation block are touched.
struct EXP_NODE
{
    char pad_000[0x20];   // +0x00 .. +0x1F
    dword m_ownerId;      // +0x20 entity id the fire effect belongs to
    char pad_024[0x11C];  // +0x24 .. +0x13F
    float x;              // +0x140
    float y;              // +0x144
    float z;              // +0x148
    float rotX;           // +0x14C
    float rotY;           // +0x150
    float rotZ;           // +0x154
};

class EXP_PIECE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);
    virtual long Execute(dword delta);

    VAPI *m_api;         // +0x158
    SERVICE *m_service;  // +0x15C
    float m_vx;          // +0x160
    float m_vy;          // +0x164
    float m_vz;          // +0x168
    char pad_16C[0x28];  // +0x16C .. +0x193
    long m_fireHandle;   // +0x194 fire effect handle
    long m_lifetimeMs;   // +0x198 remaining life in milliseconds
};

#endif
