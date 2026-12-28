#ifndef _MARKER_ELEMENT_H_
#define _MARKER_ELEMENT_H_

#include "d_types.h"
#include "game_entity.h"
#include "face.h"
#include "vapi.h"
#include "service.h"

// One of the sixteen markers MARKER.dll keeps: a rising pointer sprite that
// fades out. Object 0x48 bytes; the only virtual function is the destructor
// (its vtable is one slot). The vertex block at +0x28 is what SERVICE::DrawSpriteQuads
// draws.

class MARKER_ELEMENT
{
public:
    MARKER_ELEMENT();
    virtual ~MARKER_ELEMENT();

    void Spawn(dword id);
    void Kill();
    void Realize(float delta);
    void UpdatePosition();
    float GetOffset();

    VAPI *m_api;                   // +0x04
    SERVICE *m_service;            // +0x08
    char m_dead;                   // +0x0C
    dword m_target;                // +0x10
    float m_offset;                // +0x14
    float m_angle;                 // +0x18
    float m_life;                  // +0x1C
    float m_speed;                 // +0x20
    float m_baseY;                 // +0x24
    SPRITE_TRAIL_VERTEX m_vertex;  // +0x28 .. +0x47
};

#endif
