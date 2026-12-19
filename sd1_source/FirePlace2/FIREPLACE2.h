#ifndef _FIREPLACE2_H_
#define _FIREPLACE2_H_

#include "d_types.h"
#include "engine_views.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the type 0x0D / 0x0E payloads starting at message->reserved.
union FIREPLACE2_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FirePlace2.dll: the rotated two-triangle "fire2.tf" flame with one mesh node
// and a fade/scale transition driven by message type 0x0D. Object 0x1A4 - the
// shared 0x158 base prefix, then the texture/frame/handles clock, the fade
// fields, the texture offsets, radius/height, the node pointer and the
// api/renderer/service2 triple at +0x198..+0x1A3.
struct FIREPLACE2_STATE
{
    dword m_00;            // +0x00
    dword m_04;            // +0x04
    dword m_08;            // +0x08
    float m_0C;            // +0x0C
    VEC3_UNION colour; // +0x10 .. +0x1B
};

// The engine node VAPI/SERVICE v40 resolves a handle to: kind at +0x08,
// position at +0x0C, colour at +0x24..+0x2C and two floats at +0x30/+0x34.


class FIREPLACE2_BASE : public Entity
{
public:
    FIREPLACE2_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_04;            // +0x004
    dword m_08;            // +0x008
    dword m_flags;         // +0x00C
    long  m_handle;        // +0x010
    dword m_14;            // +0x014
    dword m_18;            // +0x018
    char  pad0[0x04];      // +0x01C .. +0x01F
    dword m_20;            // +0x020
    char  pad1[0x10];      // +0x024 .. +0x033
    long  m_34;            // +0x034
    char  pad2[0x4C];      // +0x038 .. +0x083
    char  m_84[0x30];      // +0x084 .. +0x0B3
    float m_B4[3];         // +0x0B4 .. +0x0BF
    char  m_C0[4];         // +0x0C0 .. +0x0C3
    char  pad3[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    VEC3_UNION m_pos; // +0x140 .. +0x14B
    VEC3_UNION m_dir; // +0x14C .. +0x157 (y at +0x150 is the angle)
};

class FIREPLACE2 : public FIREPLACE2_BASE
{
public:
    virtual ~FIREPLACE2();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    char  pad_158[4];      // +0x158 .. +0x15B
    long  m_15C;           // +0x15C "fire2.tf" texture handle
    long  m_160;           // +0x160 frame 0..15
    long  m_164;           // +0x164 first node handle (init -1, unused)
    long  m_168;           // +0x168 second node handle
    long  m_16C;           // +0x16C service2 handle (never initialised in Init)
    long  m_170;           // +0x170 50 ms clock
    long  m_174;           // +0x174 fade frame count
    float m_178;           // +0x178 remaining x offset
    float m_17C;           // +0x17C remaining z offset
    byte  m_180;           // +0x180 ready flag
    byte  m_181;           // +0x181 Realize toggle
    char  pad_182[2];      // +0x182 .. +0x183
    float m_184;           // +0x184 horizontal texture offset
    float m_188;           // +0x188 vertical texture offset
    float m_18C;           // +0x18C radius
    float m_190;           // +0x190 height
    RENDER_NODE_UNION * m_194; // +0x194 node pointer
    VAPI    *m_api;        // +0x198
    SERVICE *m_renderer;   // +0x19C context 2
    SERVICE *m_service2;   // +0x1A0 context 3
};

#endif
