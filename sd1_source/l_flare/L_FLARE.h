#ifndef _L_FLARE_H_
#define _L_FLARE_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the 0x0E payload starting at message->reserved.
union LFLARE_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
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
        struct
        {
            float x;
            float y;
            float z;
        };

        float f[3];
        dword bits[3];
    };

    LFLARE_VEC3()
    {
    }

    LFLARE_VEC3(float xValue, float yValue, float zValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
    }
};

static inline LFLARE_VEC3 operator+(const LFLARE_VEC3 &left, const LFLARE_VEC3 &right)
{
    return LFLARE_VEC3(left.x + right.x, left.y + right.y, left.z + right.z);
}

static inline LFLARE_VEC3 operator-(const LFLARE_VEC3 &left, const LFLARE_VEC3 &right)
{
    return LFLARE_VEC3(left.x - right.x, left.y - right.y, left.z - right.z);
}

static inline LFLARE_VEC3 operator*(const LFLARE_VEC3 &vec, float scale)
{
    return LFLARE_VEC3(vec.x * scale, vec.y * scale, vec.z * scale);
}

// The engine face record SERVICE::DrawProjectedTriangles draws (three vertices per triangle).
// angles at +0x24, the screen rect at +0x30..+0x3F and the projection factor
// at +0x44.
struct LFLARE_VIEW
{
    char pad_000[0x18];  // +0x00 .. +0x17
    LFLARE_VEC3 pos;     // +0x18
    LFLARE_VEC3 angle;   // +0x24
    long left;           // +0x30
    long top;            // +0x34
    long right;          // +0x38
    long bottom;         // +0x3C
    char pad_040[4];     // +0x40 .. +0x43
    float project;       // +0x44
};

// One entry of the built-in lens-flare layout table (28 bytes).
struct LFLARE_RECORD
{
    long texture;  // +0x00 texture slot 0..3
    float pos;     // +0x04 position along centre -> sun
    float size;    // +0x08 size as a fraction of the screen width
    float r;       // +0x0C red
    float g;       // +0x10 green
    float b;       // +0x14 blue
    float pad;     // +0x18
};

// Shared base class in the first translation unit (BASE.cpp), the same shape
// as the other entity bases: Entity's nine slots plus SetValue and Set6.
class L_FLARE_BASE : public Entity
{
public:
    L_FLARE_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);  // slot 9
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4,
                               float value5);  // slot 10

    dword m_id;          // +0x004 entity id
    dword unk_08;        // +0x008 unused
    dword m_flags;       // +0x00C object flags
    long m_handle;       // +0x010 default model handle (-1)
    dword unk_14;        // +0x014 unused
    dword unk_18;        // +0x018 set to 1 by the constructor
    dword unk_1C;        // +0x01C unused
    dword unk_20;        // +0x020 unused
    char pad_024[0x60];  // +0x024 .. +0x083
    dword m_matrix[16];  // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F zeroed by the constructor
    char pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157, the six SetValue slots
};

class L_FLARE : public L_FLARE_BASE
{
public:
    L_FLARE()
    {
        m_sunValid = 0;
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    void DrawQuad(long x, long y, long size, dword color, dword texture);

    long m_tex[4];                // +0x158 .. +0x167 texture handles
    LFLARE_VEC3 m_sun;            // +0x168
    dword m_sunValid;             // +0x174
    float m_baseAlpha;            // +0x178 0.5
    float m_fade;                 // +0x17C 0..1
    float m_deltaSeconds;         // +0x180 delta in seconds
    LFLARE_VEC3 m_lastCenter;     // +0x184 last projected sun
    float m_alpha;                // +0x190
    LFLARE_VEC3 m_screenCenter;   // +0x194
    LFLARE_VEC3 m_sunOffset;      // +0x1A0
    float unk_1AC;                // +0x1AC unused
    dword m_visible;              // +0x1B0
    LFLARE_VIEW *m_view;          // +0x1B4
    LFLARE_RECORD m_records[17];  // +0x1B8 .. +0x393
    VAPI *m_api;                  // +0x394
    SERVICE *m_renderer;          // +0x398
};

#endif
