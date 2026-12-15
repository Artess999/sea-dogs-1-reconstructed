#ifndef _FAKELS_GROUP_H_
#define _FAKELS_GROUP_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Fakels_Group.dll: a group of up to 64 "fire" billboards driven by an animated
// model ("fkl"-style frames). Two classes: the shared 0x158-byte base with the
// nine Entity slots plus SetValue/Set6, and the derived 0x600-byte instance the
// factory returns.

struct FGROUP_POINT
{
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08
};

// One frame of the animated model SERVICE::v21 returns: the static/animated
// flag at +0x00, the fixed position at +0x14, the 3-char name at +0x24 and
// the 3x4 transform matrix at +0x54.
struct FGROUP_FRAME
{
    dword m_00;          // +0x00
    char  pad0[0x10];    // +0x04 .. +0x13
    float x;             // +0x14
    float y;             // +0x18
    float z;             // +0x1C
    char  pad1[0x04];    // +0x20 .. +0x23
    char  name[4];       // +0x24
    char  pad2[0x2C];    // +0x28 .. +0x53
    float matrix[16];    // +0x54 .. +0x93
};

// The node of the billboard group: the position at +0x0C and the five payload
// dwords at +0x24..+0x34.
struct FGROUP_NODE
{
    char  pad0[0x0C];    // +0x00 .. +0x0B
    FGROUP_POINT pos;    // +0x0C .. +0x17
    char  pad1[0x0C];    // +0x18 .. +0x23
    dword m_24;          // +0x24
    dword m_28;          // +0x28
    dword m_2C;          // +0x2C
    dword m_30;          // +0x30
    dword m_34;          // +0x34
};

#pragma pack(push, 1)
// Type 0x0E payload starting at message +0x14: a 3-byte tag, an unaligned
// length and the variable-length model name that ends the record header.
struct FGROUP_MESSAGE_0E
{
    char  tag[3];           // +0x00 (= message +0x14)
    dword len;              // +0x03 (= message +0x17)
    char  name[1];          // +0x07 (= message +0x1B), variable length
};

// The seven fixed fields following the name in a type 0x0E message.
struct FGROUP_MESSAGE_TAIL
{
    dword valA;             // +0x00
    dword valB;             // +0x04
    dword valC;             // +0x08
    dword valD;             // +0x0C
    dword valE;             // +0x10
    dword model;            // +0x14
    float m_5FC;            // +0x18
};
#pragma pack(pop)

class FAKELS_GROUP_BASE : public Entity
{
public:
    FAKELS_GROUP_BASE();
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
    char  pad0[0x68];      // +0x01C .. +0x083
    dword m_84[0x10];      // +0x084 .. +0x0C3
    char  pad1[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    char  pad2[0x30];      // +0x110 .. +0x13F
    union
    {
        struct
        {
            float m_pos[3];        // +0x140 .. +0x14B
            float m_dir[3];        // +0x14C .. +0x157
        };
        float m_value[6];
        dword m_bits[6];
    };
};

class FAKELS_GROUP : public FAKELS_GROUP_BASE
{
public:
    virtual ~FAKELS_GROUP();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    VAPI    *m_api;            // +0x158
    SERVICE *m_renderer;       // +0x15C
    FGROUP_POINT m_points[64]; // +0x160 .. +0x45F
    long   m_handles[64];      // +0x460 .. +0x55F
    long   m_model;            // +0x560
    dword  m_564;              // +0x564 animated flag
    word   m_state[64];        // +0x568 .. +0x5E7 frame index per point
    dword  m_5E8;              // +0x5E8 alive flag
    long   m_5EC;              // +0x5EC point count
    long   m_5F0;              // +0x5F0 texture handle
    long   m_5F4;              // +0x5F4 frame 0..15
    long   m_5F8;              // +0x5F8 100 ms clock
    float  m_5FC;              // +0x5FC vertical offset (0.2)
};

#endif
