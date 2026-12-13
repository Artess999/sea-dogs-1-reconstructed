#ifndef _MARKER_ELEMENT_H_
#define _MARKER_ELEMENT_H_

#include "d_types.h"
#include "vapi.h"
#include "service.h"

// One of the sixteen markers MARKER.dll keeps: a rising pointer sprite that
// fades out. Object 0x48 bytes; the only virtual function is the destructor
// (its vtable is one slot). The vertex block at +0x28 is what SERVICE slot 0xB0
// draws.
struct MARKER_VERTEX
{
    dword m_00;    // +0x00
    float x;       // +0x04
    float y;       // +0x08
    float z;       // +0x0C
    float u;       // +0x10 (0.1)
    dword m_14;    // +0x14
    dword color;   // +0x18
    dword m_1C;    // +0x1C
};

// The node the target id resolves to: the size field the marker offset scales
// with at +0x134 and the translation at +0x140.
struct MARKER_NODE
{
    char  pad0[0x134];
    float m_134;       // +0x134
    char  pad1[0x08];  // +0x138 .. +0x13F
    float x, y, z;     // +0x140 .. +0x14B
};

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

    VAPI * m_api;          // +0x04
    SERVICE * m_service;   // +0x08
    char  m_dead;          // +0x0C
    dword m_target;        // +0x10
    float m_offset;        // +0x14
    float m_angle;         // +0x18
    float m_life;          // +0x1C
    float m_speed;         // +0x20
    float m_baseY;         // +0x24
    MARKER_VERTEX m_vertex; // +0x28 .. +0x47
};

#endif
