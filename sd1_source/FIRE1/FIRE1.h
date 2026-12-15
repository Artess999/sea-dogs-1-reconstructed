#ifndef _FIRE1_H_
#define _FIRE1_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): position, radius, height and angle.
struct FIRE1_MESSAGE_0E
{
    float x;                // +0x00 (= message +0x10)
    float y;                // +0x04 (= message +0x14)
    float z;                // +0x08 (= message +0x18)
    float radius;           // +0x0C (= message +0x1C)
    float height;           // +0x10 (= message +0x20)
    float angle;            // +0x14 (= message +0x24)
};

// FIRE1.dll: the two-triangle "fire2.tf" flame with two attached nodes and a
// "fire_tn" sound. Object 0x1A0 - the shared 0x158 base prefix, then the
// texture/frame/handles clock, the two node handles, the sound handle, the
// animation offsets and the api/renderer/service2 triple at +0x194..+0x19F.
struct FIRE1_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// One vertex of the three-vertex face SERVICE::v10 draws: the same 0x20-byte
// layout the other billboard modules use.
struct FIRE1_FACE
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float u;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float tw;       // +0x18
    float th;       // +0x1C
};

// The renderer state SERVICE::v29 returns and v30 commits.
struct FIRE1_STATE
{
    dword m_00;     // +0x00
    dword m_04;     // +0x04
    dword m_08;     // +0x08
    float m_0C;     // +0x0C
    float m_10;     // +0x10
    float m_14;     // +0x14
    float m_18;     // +0x18
};

// The engine node VAPI::v40 resolves a handle to: kind at +0x08, position at
// +0x0C and the five floats at +0x24..+0x34 that Realize animates.
struct FIRE1_NODE
{
    char  pad0[0x08];    // +0x00 .. +0x07
    dword m_kind;        // +0x08
    FIRE1_VEC3 pos;      // +0x0C .. +0x17
    char  pad1[0x0C];    // +0x18 .. +0x23
    FIRE1_VEC3 colour;   // +0x24 .. +0x2F
    float m_30;          // +0x30
    float m_34;          // +0x34
};

class FIRE1_BASE : public Entity
{
public:
    FIRE1_BASE();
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
    FIRE1_VEC3 m_pos;      // +0x140 .. +0x14B
    FIRE1_VEC3 m_dir;      // +0x14C .. +0x157
};

class FIRE1 : public FIRE1_BASE
{
public:
    virtual ~FIRE1()
    {
        if (m_16C >= 0)
            m_service2->v03(m_16C, 0);
        if (m_164 >= 0)
            m_renderer->v39(m_164);
        if (m_168 >= 0)
            m_renderer->v39(m_168);
    }
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    char  pad_158[4];      // +0x158 .. +0x15B
    long  m_15C;           // +0x15C "fire2.tf" texture handle
    long  m_160;           // +0x160 frame 0..15
    long  m_164;           // +0x164 first node handle
    long  m_168;           // +0x168 second node handle
    long  m_16C;           // +0x16C "fire_tn" sound handle
    long  m_170;           // +0x170 50 ms clock
    dword m_174;           // +0x174 delta accumulator
    byte  m_178;           // +0x178 ready flag
    char  pad_179[3];      // +0x179 .. +0x17B
    float m_17C;           // +0x17C horizontal texture offset
    float m_180;           // +0x180 vertical texture offset
    float m_184;           // +0x184 height from message
    float m_188;           // +0x188 x offset from radius/angle
    float m_18C;           // +0x18C z offset from radius/angle
    FIRE1_NODE * m_190;    // +0x190 second node pointer
    VAPI    *m_api;        // +0x194
    SERVICE *m_renderer;   // +0x198 context 2
    SERVICE *m_service2;   // +0x19C context 3
};

#endif
