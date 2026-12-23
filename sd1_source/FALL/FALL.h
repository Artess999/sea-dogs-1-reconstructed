#ifndef _FALL_H_
#define _FALL_H_

#include <string.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
union FALL_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FALL.dll: sea-current / falling-water physics entity. The 0x18C-byte
// object owns a 4x4 transform matrix, a 3-axis extent, position and velocity
// pairs, and a few simulation vectors driven by message 0x0E.
// dword and the returned pointer is the id array.
struct FALL_SCAN_OUT
{
    dword count;   // +0x00
    dword unk_04;  // +0x04
    dword unk_08;  // +0x08
    dword unk_0C;  // +0x0C
};

// The "sea" object reached through VAPI s40(s42("sea", 0)). Slot 0x2C
// returns the water height at (x, z).

// Target object returned by VAPI s40(id): flags at +0x0C, handle at +0x10,
// 4x4 transform matrix at +0x84.
struct FALL_OBJECT
{
    byte pad_000[0x0C];  // +0x00 .. +0x0B
    dword flags;         // +0x0C
    dword m_handle;      // +0x10
    byte pad_014[0x70];  // +0x14 .. +0x83
    float matrix[16];    // +0x84 .. +0xC3
};

// Group descriptor returned by SERVICE::GetTrack; point count is at +0x08.
struct FALL_GROUP
{
    dword unk_00;  // +0x00
    dword unk_04;  // +0x04
    int count;     // +0x08
};

// One group point (stride 0x28). Only x/y/z are read.
struct FALL_POINT
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    byte unk_0C[0x1C];  // +0x0C .. +0x27
};

// The 0x158 base prefix shared with the other effect entities.
class FALL_BASE : public Entity
{
public:
    FALL_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010 (ctor -1)
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018 (ctor 1)
    char pad_01C[0x68];   // +0x01C .. +0x083
    float m_matrix[16];   // +0x084 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    char pad_110[0x0C];   // +0x110 .. +0x11B
    float m_halfExtentX;  // +0x11C
    float m_halfExtentY;  // +0x120
    float m_halfExtentZ;  // +0x124
    char pad_128[0x18];   // +0x128 .. +0x13F

    union
    {
        float f[6];
        dword u[6];
    } m_values;  // +0x140 .. +0x157

    CVECTOR GetPos() const
    {
        return CVECTOR(m_values.f[0], m_values.f[1], m_values.f[2]);
    }

    void SetPos(const CVECTOR &value)
    {
        m_values.f[0] = value.x;
        m_values.f[1] = value.y;
        m_values.f[2] = value.z;
    }

    CVECTOR GetVel() const
    {
        return CVECTOR(m_values.f[3], m_values.f[4], m_values.f[5]);
    }

    void SetVel(const CVECTOR &value)
    {
        m_values.f[3] = value.x;
        m_values.f[4] = value.y;
        m_values.f[5] = value.z;
    }
};

class FALL : public FALL_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_state;                 // +0x158
    float m_mass;                  // +0x15C payload buoyancy divisor
    CVECTOR m_velocity;            // +0x160
    CVECTOR m_angularVelocity;     // +0x16C
    CVECTOR unk_vec3;              // +0x178
    VAPI *m_api;                   // +0x184
    SERVICE *m_service;            // +0x188
};

#endif
