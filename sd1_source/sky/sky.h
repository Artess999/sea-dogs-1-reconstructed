#ifndef _SKY_H_
#define _SKY_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// sky.dll: a procedural sky dome. One class (0xD8 bytes) drawing a radial
// grid of textured quads with Service::v10, coloured by a directional
// light/exponent pair supplied by message type 0x0E.

struct SKY_VEC3
{
    float x;
    float y;
    float z;
};

// One vertex of the three-vertex face SERVICE::v10 draws. The +0x0C field is
// never written by this module.
struct SKY_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float u;        // +0x0C
    dword color;    // +0x10
    dword shade;    // +0x14
    float tw;       // +0x18
    float th;       // +0x1C
};

// The type 0x0E message payload starting at message->reserved.
struct SKY_MESSAGE_PAYLOAD
{
    float m_9C;        // +0x00 (message +0x10)
    float m_A0;        // +0x04 (message +0x14)
    dword v2;          // +0x08 (message +0x18)
    dword v3;          // +0x0C (message +0x1C)
    dword v4;          // +0x10 (message +0x20)
    dword m_B4;        // +0x14 (message +0x24)
    SKY_VEC3 light;    // +0x18 (message +0x28)
    float m_A4;        // +0x24 (message +0x34)
};

// The view descriptor VAPI::v75 returns: camera position at +0x18 and the
// look vector at +0x24.
struct SKY_VIEW
{
    char pad0[0x18];
    SKY_VEC3 pos;   // +0x18
    SKY_VEC3 dir;   // +0x24
};

class SKY : public Entity
{
public:
    SKY();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_handle;         // +0x010
    char  pad0[0x70];       // +0x014 .. +0x083
    float m_84;             // +0x084 animation phase
    float m_88;             // +0x088
    float m_8C;             // +0x08C
    VAPI * m_api;           // +0x090
    SERVICE * m_service;    // +0x094
    float m_98;             // +0x098
    float m_9C;             // +0x09C texel scale
    float m_A0;             // +0x0A0 phase speed
    float m_A4;             // +0x0A4 pow exponent
    long  m_A8;             // +0x0A8 colour range high
    long  m_AC;             // +0x0AC packed message dword
    long  m_B0;             // +0x0B0 colour range low
    dword m_B4;             // +0x0B4 colour
    long  m_B8;             // +0x0B8 timer
    long  m_BC;             // +0x0BC randomize enable
    SKY_VEC3 m_light;       // +0x0C0 light x/y/z
    long  m_CC;             // +0x0CC red scale
    long  m_D0;             // +0x0D0 green scale
    long  m_D4;             // +0x0D4 blue scale
};

#endif
