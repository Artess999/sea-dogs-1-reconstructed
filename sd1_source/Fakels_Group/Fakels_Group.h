#ifndef _FAKELS_GROUP_H_
#define _FAKELS_GROUP_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Fakels_Group.dll: a group of up to 64 "fire" billboards driven by an animated
// model ("fkl"-style frames). Two classes: the shared 0x158-byte base with the
// nine Entity slots plus SetValue/SetAllValues, and the derived 0x600-byte
// instance the factory returns.

// One frame of the animated model SERVICE::GetTrack returns: the static/animated
// flag at +0x00, the fixed position at +0x14, the 3-char name at +0x24 and
// the 3x4 transform matrix at +0x54.
struct FGROUP_FRAME
{
    dword m_isAnimated;  // +0x00
    int m_unk_04;        // +0x04
    int m_frameBase;     // +0x08
    int m_keyOffset;     // +0x0C
    float m_radius;      // +0x10
    float x;             // +0x14
    float y;             // +0x18
    float z;             // +0x1C
    dword m_flags;       // +0x20
    char name[4];        // +0x24
    char pad_28[0x2C];   // +0x28 .. +0x53
    float matrix[16];    // +0x54 .. +0x93
};

// Typed cursor over the variable-length type 0x0E payload starting at
// message +0x14: a 3-byte tag, an unaligned dword name length, the
// zero-padded texture name, two scalar values, the RGB colour triple,
// the model dword and the vertical offset.

class FAKELS_GROUP : public GAME_ENTITY
{
public:
    virtual ~FAKELS_GROUP();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;                // +0x158
    SERVICE *m_renderer;        // +0x15C
    CVECTOR m_points[64];       // +0x160 .. +0x45F
    long m_handles[64];         // +0x460 .. +0x55F
    long m_model;               // +0x560
    dword m_animated;           // +0x564 animated flag
    word m_pointFrames[64];     // +0x568 .. +0x5E7 frame index per point
    dword m_alive;              // +0x5E8 alive flag
    long m_pointCount;          // +0x5EC point count
    long m_texture;             // +0x5F0 texture handle
    long m_frame;               // +0x5F4 frame 0..15
    long m_clock;               // +0x5F8 100 ms clock
    float m_verticalOffset;     // +0x5FC vertical offset (0.2)
};

#endif
