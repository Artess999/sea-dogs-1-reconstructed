#ifndef _SKY_H_
#define _SKY_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// sky.dll: a procedural sky dome. One class (0xD8 bytes) drawing a radial
// grid of textured quads with Service::v10, coloured by a directional
// light/exponent pair supplied by message type 0x0E.
// never written by this module.
struct SKY_FACE
{
    float x;      // +0x00
    float y;      // +0x04
    float z;      // +0x08
    float u;      // +0x0C
    dword color;  // +0x10
    dword shade;  // +0x14
    float tw;     // +0x18
    float th;     // +0x1C
};

// The type 0x0E message payload starting at message->reserved.
struct SKY_MESSAGE_PAYLOAD
{
    float texelScale;       // +0x00 (message +0x10)
    float phaseSpeed;       // +0x04 (message +0x14)
    dword rangeLowPacked;   // +0x08 (message +0x18)
    dword colorPacked;      // +0x0C (message +0x1C)
    dword rangeHighPacked;  // +0x10 (message +0x20)
    dword color;            // +0x14 (message +0x24)
    CVECTOR light;          // +0x18 (message +0x28)
    float exponent;         // +0x24 (message +0x34)
};

// The view descriptor VAPI::v75 returns: camera position at +0x18 and the
// look vector at +0x24.
struct SKY_VIEW
{
    char pad_000[0x18];
    CVECTOR pos;  // +0x18
    CVECTOR dir;  // +0x24
};

class SKY : public Entity
{
public:
    SKY();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_id;            // +0x004
    dword unk_08;          // +0x008
    dword m_flags;         // +0x00C
    long m_handle;         // +0x010
    char pad_014[0x70];    // +0x014 .. +0x083
    float m_phase;         // +0x084 animation phase
    float unk_88;          // +0x088
    float unk_8C;          // +0x08C
    VAPI *m_api;           // +0x090
    SERVICE *m_service;    // +0x094
    float unk_98;          // +0x098
    float m_texelScale;    // +0x09C texel scale
    float m_phaseSpeed;    // +0x0A0 phase speed
    float m_exponent;      // +0x0A4 pow exponent
    long m_rangeHigh;      // +0x0A8 colour range high
    long m_colorPacked;    // +0x0AC packed message dword
    long m_rangeLow;       // +0x0B0 colour range low
    dword m_color;         // +0x0B4 colour
    long m_randomTimer;    // +0x0B8 timer
    long m_randomEnabled;  // +0x0BC randomize enable
    CVECTOR m_light;       // +0x0C0 light x/y/z
    long m_redScale;       // +0x0CC red scale
    long m_greenScale;     // +0x0D0 green scale
    long m_blueScale;      // +0x0D4 blue scale
};

#endif
