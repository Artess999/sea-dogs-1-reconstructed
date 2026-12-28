#ifndef _FALL_H_
#define _FALL_H_

#include <string.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the message payload starting at message->reserved.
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
    long m_handle;       // +0x10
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

class FALL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR GetPos() const
    {
        return CVECTOR(m_value[0], m_value[1], m_value[2]);
    }

    void SetPos(const CVECTOR &value)
    {
        m_value[0] = value.x;
        m_value[1] = value.y;
        m_value[2] = value.z;
    }

    CVECTOR GetVel() const
    {
        return CVECTOR(m_value[3], m_value[4], m_value[5]);
    }

    void SetVel(const CVECTOR &value)
    {
        m_value[3] = value.x;
        m_value[4] = value.y;
        m_value[5] = value.z;
    }

    dword m_state;                 // +0x158
    float m_mass;                  // +0x15C payload buoyancy divisor
    CVECTOR m_velocity;            // +0x160
    CVECTOR m_angularVelocity;     // +0x16C
    CVECTOR unk_vec3;              // +0x178
    VAPI *m_api;                   // +0x184
    SERVICE *m_service;            // +0x188
};

#endif
