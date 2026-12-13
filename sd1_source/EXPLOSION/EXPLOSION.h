#ifndef _EXPLOSION_H_
#define _EXPLOSION_H_

#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The vapi command table: slot 0xB4 is called cdecl with the api as its first
// argument, the shape FIRE uses too.
typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b, dword c);
#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// EXPLOSION.dll: a 20-particle burst of "fire.tf" billboards. Object 0x384:
// the emitter origin at +0x84, a 500 ms budget at +0xA0, the particle array at
// +0xA8 (stride 0x24) and two services - the draw one at +0x37C and the
// "eboom" one at +0x380.
struct EXPLOSION_VEC3
{
    float x;
    float y;
    float z;
};

// The draw pass measures each particle's velocity twice: once for the speed
// the position integrates and once for the normalization. VC6 inlines this
// helper at both call sites and does not merge the two `fsqrt`s, which is what
// the reference does - one `sqrt()` expression written twice is folded into a
// single one.
inline float EXPLOSION_LENGTH(const EXPLOSION_VEC3 & v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// One particle (0x24 bytes): the life limit/counter, the ratio the draw and
// update passes test, the current position and the launch velocity.
struct EXPLOSION_PARTICLE
{
    dword limit;                 // +0x00
    dword counter;               // +0x04
    float ratio;                 // +0x08
    EXPLOSION_VEC3 pos;          // +0x0C
    EXPLOSION_VEC3 vel;          // +0x18
};

// The payload of message type 0x0E: the position at +0x14 and the direction
// the pass folds into the emitter origin at 10% at +0x24.
struct EXPLOSION_MSG
{
    dword pad0[5];               // +0x00 .. +0x13
    EXPLOSION_VEC3 pos;          // +0x14
    dword pad1[1];               // +0x20
    EXPLOSION_VEC3 dir;          // +0x24
};

class EXPLOSION : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;                  // +0x004
    char  pad0[0x04];            // +0x008
    dword m_flags;               // +0x00C
    long  m_handle;              // +0x010
    char  pad1[0x70];            // +0x014 .. +0x083
    EXPLOSION_VEC3 m_origin;     // +0x084
    float m_90;                  // +0x090
    float m_94;                  // +0x094
    float m_98;                  // +0x098
    char  pad2[0x04];            // +0x09C
    long  m_A0;                  // +0x0A0
    char  pad3[0x04];            // +0x0A4
    EXPLOSION_PARTICLE m_particle[20];  // +0x0A8 .. +0x377
    VAPI * m_api;                // +0x378
    SERVICE * m_service;         // +0x37C
    SERVICE * m_service2;        // +0x380
};

#endif
