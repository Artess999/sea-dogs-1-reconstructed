#ifndef _SEA_H_
#define _SEA_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"
#include "engine_views.h"
#include "sea_entity.h"

// The object behind the 0x12C view slot (v75(v73(viewIndex))): a camera view
// with its fov scale at +0x10, world position at +0x18 and euler angles at
// +0x24.
struct SEA_VIEW
{
    byte pad_00[0x10];  // +0x00 .. +0x0F
    float m_fovScale;   // +0x10
    float pad_14;       // +0x14
    CVECTOR pos;        // +0x18 .. +0x23
    CVECTOR ang;        // +0x24 .. +0x2F
};

// The island entity returned by v40(handle): its map rectangle at +0xB4/+0xBC,
// half extents at +0x11C/+0x124.
struct SEA_ISLAND
{
    byte pad_00[0xB4];   // +0x000 .. +0x0B3
    float m_originX;     // +0x0B4 origin x
    byte pad_B8[0x04];   // +0x0B8 .. +0x0BB
    float m_originZ;     // +0x0BC origin z
    byte pad_C0[0x5C];   // +0x0C0 .. +0x11B
    float m_halfWidth;   // +0x11C half width
    float pad_120;       // +0x120
    float m_halfHeight;  // +0x124 half height
};

// One dword of the sequential message payload cursor.
union SEA_MESSAGE_VALUE
{
    dword dwordValue;
    float floatValue;
};

// The transform builder at 0x100032F0: a thiscall that fills a 4x4 matrix at
// ECX from three integer translation values and three float angles.
struct SEA_MATRIX
{
    float m[16];

    void Build(float tx, float ty, float tz, float ax, float ay, float az, float);
};

#endif
