#ifndef _BINOKULAR_H_
#define _BINOKULAR_H_

#include "d_types.h"
#include "camera.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Binokular.dll: the binocular/vignette overlay. Init takes the api and the
// service, loads Binokular2.tf and clears the built flag; f4 (slot 4, the
// two-argument per-frame slot) builds the four quads on the first call and then
// sets the engine states and draws two of them every frame. Object size 0x134.
class BINOKULAR : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Realize(dword a, long b);

    void SetQuad(TEXTURED_SPRITE_FACE *q, float x, float y, float u, float v, float w, float h, dword color,
                 dword back);

    dword m_id;                      // +0x004
    dword m_8;                       // +0x008
    dword m_flags;                   // +0x00C
    char m_pad[0x74];                // +0x010 .. +0x083
    VAPI *m_api;                     // +0x084
    SERVICE *m_service;              // +0x088
    dword m_ready;                   // +0x08C
    TEXTURED_SPRITE_FACE m_face[4];  // +0x090 .. +0x10F
    TEXTURED_SPRITE_FACE m_copy;     // +0x110 .. +0x12F
    dword m_texture;                 // +0x130
};

#endif
