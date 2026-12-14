#ifndef _SPYGLASS_H_
#define _SPYGLASS_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The engine face record the draw call (SERVICE slot 0x30) reads: position,
// the texture corners, the colour pair and two trailing values.
struct SPYGLASS_FACE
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

// The 0x60-byte descriptor the api view calls take: mode at +0x00, handle at
// +0x08, flag at +0x0C, scale at +0x10, the integer rect at +0x30..+0x3F and
// a byte flag at +0x5C.
struct SPYGLASS_DESC
{
    dword mode;        // +0x00
    dword pad04[1];    // +0x04
    dword handle;      // +0x08
    dword flag;        // +0x0C
    float scale;       // +0x10
    char  pad14[0x1C]; // +0x14 .. +0x2F
    long  left;        // +0x30
    long  top;         // +0x34
    long  right;       // +0x38
    long  bottom;      // +0x3C
    char  pad40[0x1C]; // +0x40 .. +0x5B
    byte  flag5C;      // +0x5C
    char  pad5D[7];    // +0x5D .. +0x63
};

// The camera object VAPI::v75 returns: integer centre/size at +0x4C..+0x54.
struct SPYGLASS_CAMERA
{
    char pad00[0x4C];  // +0x00 .. +0x4B
    long x;            // +0x4C
    long y;            // +0x50
    long size;         // +0x54
};

// Shared base class in the first translation unit (BASE.cpp), the same shape
// as the other entity bases: six value slots and a six-float value array.
class SPYGLASS_BASE : public Entity
{
public:
    SPYGLASS_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);   // slot 9
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);                       // slot 10

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    dword m_10;             // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    dword m_1C;             // +0x01C
    dword m_20;             // +0x020
    char  m_pad0[0x60];     // +0x024 .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  m_pad1[0x40];     // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  m_pad2[0x30];     // +0x110 .. +0x13F
    float m_value[6];       // +0x140 .. +0x157
};

// SPYGLASS.dll: the spyglass overlay entity. Init takes the engine interface and
// renderer, builds the two screen triangles and the 32-segment circular ocean
// fan, loads "opocean2.tf" and creates the view descriptor. f5 handles the A/D
// zoom keys and the G toggle; f4 draws the ocean while the camera is active.
// Object size 0xE40.
class SPYGLASS : public SPYGLASS_BASE
{
public:
    virtual ~SPYGLASS()
    {
        m_api->v62(0, m_04, 0);
        if (m_view >= 0)
            m_api->v69((dword)m_view);
    }

    virtual dword Init(void * api);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void BuildOcean(float cx, float cy, float radius);

    VAPI    *m_api;          // +0x158
    SERVICE *m_service;      // +0x15C
    long     m_view;         // +0x160
    dword    m_camera;       // +0x164
    dword    m_texture;      // +0x168
    dword    m_active;       // +0x16C
    dword    m_skip;         // +0x170
    float    m_zoom;         // +0x174
    float    m_min;          // +0x178
    float    m_max;          // +0x17C
    SPYGLASS_FACE m_face[6];        // +0x180 .. +0x23F
    SPYGLASS_FACE m_ocean[32][3];   // +0x240 .. +0xE3F
};

#endif
