#ifndef _BINOKULAR_H_
#define _BINOKULAR_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The engine's quad descriptor the draw call (SERVICE slot 0x30) reads: the
// position at +0x00, the texture corner at +0x08, the color/back pair at
// +0x10/+0x14 and two more values at +0x18/+0x1C.
struct BINOKULAR_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float tw;       // +0x18
    float th;       // +0x1C
};

// The camera view returned by vapi slot 0x75: its screen rectangle at +0x30.
struct BINOKULAR_CAMERA
{
    char  pad0[0x30];       // +0x00 .. +0x2F
    long  left;             // +0x30
    long  top;              // +0x34
    long  right;            // +0x38
    long  bottom;           // +0x3C
};

// Binokular.dll: the binocular/vignette overlay. Init takes the api and the
// service, loads Binokular2.tf and clears the built flag; f4 (slot 4, the
// two-argument per-frame slot) builds the four quads on the first call and then
// sets the engine states and draws two of them every frame. Object size 0x134.
class BINOKULAR : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);

    void SetQuad(BINOKULAR_FACE * q, float x, float y, float u, float v,
                 float w, float h, dword color, dword back);

    dword m_id;              // +0x004
    dword m_8;               // +0x008
    dword m_flags;           // +0x00C
    char  m_pad[0x74];       // +0x010 .. +0x083
    VAPI * m_api;            // +0x084
    SERVICE * m_service;     // +0x088
    dword m_ready;           // +0x08C
    BINOKULAR_FACE m_face[4];// +0x090 .. +0x10F
    BINOKULAR_FACE m_copy;   // +0x110 .. +0x12F
    dword m_texture;         // +0x130
};

#endif
