#ifndef _L_FLARE_H_
#define _L_FLARE_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): reserved dword and the sun direction.
struct LFLARE_MESSAGE_0E
{
    dword reserved;         // +0x00 (= message +0x10)
    float x;                // +0x04 (= message +0x14)
    float y;                // +0x08 (= message +0x18)
    float z;                // +0x0C (= message +0x1C)
};

// l_flare.dll: a lens-flare entity. Init loads the four lensflareN.tf
// textures and copies the 17-entry flare layout table; ProcessMessage type
// 0x0E stores the sun position; Realize converts the millisecond delta;
// f4 projects the sun and draws the 17 textured flare quads along the line
// from the screen centre to the projected sun.

struct LFLARE_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };

    LFLARE_VEC3() {}
    LFLARE_VEC3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};

static inline LFLARE_VEC3 operator + (const LFLARE_VEC3 & a,
                                      const LFLARE_VEC3 & b)
{
    return LFLARE_VEC3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline LFLARE_VEC3 operator - (const LFLARE_VEC3 & a,
                                      const LFLARE_VEC3 & b)
{
    return LFLARE_VEC3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline LFLARE_VEC3 operator * (const LFLARE_VEC3 & a, float f)
{
    return LFLARE_VEC3(a.x * f, a.y * f, a.z * f);
}

// The engine face record SERVICE::v12 draws (three vertices per triangle).
struct LFLARE_FACE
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

// The view descriptor VAPI::v75(0) returns: camera position at +0x18, camera
// angles at +0x24, the screen rect at +0x30..+0x3F and the projection factor
// at +0x44.
struct LFLARE_VIEW
{
    char pad00[0x18];       // +0x00 .. +0x17
    LFLARE_VEC3 pos;        // +0x18
    LFLARE_VEC3 angle;      // +0x24
    long left;              // +0x30
    long top;               // +0x34
    long right;             // +0x38
    long bottom;            // +0x3C
    char pad40[4];          // +0x40 .. +0x43
    float project;          // +0x44
};

// One entry of the built-in lens-flare layout table (28 bytes).
struct LFLARE_RECORD
{
    long  texture;          // +0x00 texture slot 0..3
    float pos;              // +0x04 position along centre -> sun
    float size;             // +0x08 size as a fraction of the screen width
    float r;                // +0x0C red
    float g;                // +0x10 green
    float b;                // +0x14 blue
    float pad;              // +0x18
};

// Shared base class in the first translation unit (BASE.cpp), the same shape
// as the other entity bases: Entity's nine slots plus SetValue and Set6.
class L_FLARE_BASE : public Entity
{
public:
    L_FLARE_BASE();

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
    float m_value[6];       // +0x140 .. +0x157, the six SetValue slots
};

class L_FLARE : public L_FLARE_BASE
{
public:
    L_FLARE()
    {
        m_sunValid = 0;
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    void DrawQuad(long x, long y, long size, dword color, dword texture);

    long   m_tex[4];             // +0x158 .. +0x167 texture handles
    LFLARE_VEC3 m_sun;           // +0x168
    dword  m_sunValid;           // +0x174
    float  m_base;               // +0x178 0.5
    float  m_fade;               // +0x17C 0..1
    float  m_step;               // +0x180 delta in seconds
    LFLARE_VEC3 m_center;        // +0x184 last projected sun
    float  m_alpha;              // +0x190
    LFLARE_VEC3 m_screenCenter;  // +0x194
    LFLARE_VEC3 m_sunOffset;     // +0x1A0
    float  m_1AC;                // +0x1AC
    dword  m_visible;            // +0x1B0
    LFLARE_VIEW *m_view;         // +0x1B4
    LFLARE_RECORD m_records[17]; // +0x1B8 .. +0x393
    VAPI *m_api;                 // +0x394
    SERVICE *m_renderer;         // +0x398
};

#endif
