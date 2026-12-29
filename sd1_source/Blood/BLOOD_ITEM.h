#ifndef _BLOOD_ITEM_H_
#define _BLOOD_ITEM_H_

#include "d_types.h"
#include "face.h"
#include "service.h"

// The 0x20-byte vertex record the blood item keeps in its 32-entry array.
// The reference places the first record at item+5 (immediately after the
// one-byte flag), so the record is byte-aligned.

// One frame of the model SERVICE::GetTrack returns: name at +0x24 and the 4x4
// affine matrix (15 stored floats, row stride 4) at +0x54.
struct BLOOD_FRAME
{
    int m_count;       // +0x00
    int m_unk_04;      // +0x04
    int m_frameBase;   // +0x08
    int m_keyOffset;   // +0x0C
    float m_radius;    // +0x10
    float m_centerX;   // +0x14
    float m_centerY;   // +0x18
    float m_centerZ;   // +0x1C
    dword m_flags;     // +0x20
    char name[0x30];   // +0x24 .. +0x53
    float matrix[15];  // +0x54 .. +0x8F
};

// The target object VAPI::v40 returns: the texture/frame id at +0x10 and the
// 15-float affine matrix at +0x84.
struct BLOOD_NODE
{
    char pad_00[0x10];  // +0x00 .. +0x0F
    long m_texture;     // +0x10
    char pad_14[0x70];  // +0x14 .. +0x83
    float matrix[15];  // +0x84 .. +0xBF
};

// One blood splat: the single virtual destructor gives the one-slot vtable at
// 0x100060e0. Object size 0x588: flag at +4, 32 vertex records at +5 and the
// 32 launch-velocity triples at +0x408.
class BLOOD_ITEM
{
public:
    BLOOD_ITEM();
    virtual ~BLOOD_ITEM();

    void Spawn(float *matrix, float *scale, BLOOD_FRAME *frame);
    void Update(SERVICE *service, dword delta);

    byte m_free;                       // +0x004 1 = free/unspawned, 0 = live
    SPRITE_TRAIL_VERTEX m_vertex[32];  // +0x005 .. +0x404
    float m_vel[32][3];                // +0x408 .. +0x587
};

#endif
