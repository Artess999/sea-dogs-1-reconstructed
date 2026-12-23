#ifndef _EXPLOSION_H_
#define _EXPLOSION_H_

#include <math.h>
#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "cvector.h"

// The vapi command table: slot 0xB4 is called cdecl with the api as its first
// argument, the shape FIRE uses too.

// EXPLOSION.dll: a 20-particle burst of "fire.tf" billboards. Object 0x384:
// the emitter origin at +0x84, a 500 ms budget at +0xA0, the particle array at
// +0xA8 (stride 0x24) and two services - the draw one at +0x37C and the
// "eboom" one at +0x380.
// the position integrates and once for the normalization. VC6 inlines this
// helper at both call sites and does not merge the two `fsqrt`s, which is what
// the reference does - one `sqrt()` expression written twice is folded into a
// single one.
inline float EXPLOSION_LENGTH(const CVECTOR &v)
{
    float z = v.z;
    float y = v.y;
    float x = v.x;
    return (float)sqrt(x * x + y * y + z * z);
}

// One particle (0x24 bytes): the life limit/counter, the ratio the draw and
// update passes test, the current position and the launch velocity.
struct EXPLOSION_PARTICLE
{
    dword limit;    // +0x00
    dword counter;  // +0x04
    float ratio;    // +0x08
    CVECTOR pos;    // +0x0C
    CVECTOR vel;    // +0x18
};

// The 0x1C-byte body carried at message +0x14: the position at +0x00, an
// unresolved dword at +0x0C, and the direction folded into the emitter origin
// at 10% at +0x10 (message +0x24).
struct EXPLOSION_MSG_BODY
{
    VEC3_UNION pos;  // +0x00 (= message +0x14)
    dword unk_0C;    // +0x0C (= message +0x20)
    VEC3_UNION dir;  // +0x10 (= message +0x24)
};

// The payload of message type 0x0E: the message head and reserved dword are
// followed by the body.
struct EXPLOSION_MSG
{
    MESSAGE_HEAD head;        // +0x00 .. +0x0F
    dword reserved;           // +0x10
    EXPLOSION_MSG_BODY body;  // +0x14
};

class EXPLOSION : public Entity
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_id;                         // +0x004
    char pad0[0x04];                    // +0x008
    dword m_flags;                      // +0x00C
    long m_handle;                      // +0x010
    char pad1[0x70];                    // +0x014 .. +0x083
    VEC3_UNION m_origin;                // +0x084
    float unk_90;                       // +0x090
    float unk_94;                       // +0x094
    float unk_98;                       // +0x098
    char pad2[0x04];                    // +0x09C
    long m_budget;                      // +0x0A0
    char pad3[0x04];                    // +0x0A4
    EXPLOSION_PARTICLE m_particle[20];  // +0x0A8 .. +0x377
    VAPI *m_api;                        // +0x378
    SERVICE *m_service;                 // +0x37C
    SOUND_API *m_soundService;          // +0x380
};

#endif
