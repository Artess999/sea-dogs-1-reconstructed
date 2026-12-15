#ifndef _FIRE2_H_
#define _FIRE2_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): the flame position.
struct FIRE2_MESSAGE_0E
{
    float x;                // +0x00 (= message +0x10)
    float y;                // +0x04 (= message +0x14)
    float z;                // +0x08 (= message +0x18)
};

// Fire2.dll: the candle flame. Object 0x184 - the same 0x158 base prefix FIRE
// uses (position at +0x140, direction at +0x14C), then the two flame textures,
// the frame counters and the api/service pair at +0x17C/+0x180. The factory
// takes no argument here too: the export is ?CreateEntity@@YAPAVEntity@@XZ.
struct FIRE2_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// The engine frame record SERVICE::v21 fills: a float at +0x18, the frame name
// at +0x24 (the message pass looks for "up").
struct FIRE2_FRAME
{
    char  pad0[0x18];    // +0x00 .. +0x17
    float value;         // +0x18
    char  pad1[0x08];    // +0x1C .. +0x23
    char  name[4];       // +0x24
};

class FIRE2_BASE : public Entity
{
public:
    FIRE2_BASE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_id;            // +0x004
    dword m_8;             // +0x008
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
    FIRE2_VEC3 m_pos;      // +0x140 .. +0x14B
    FIRE2_VEC3 m_dir;      // +0x14C .. +0x157
};

class FIRE2 : public FIRE2_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    byte  m_158;           // +0x158 (texture selector)
    char  pad_159[3];      // +0x159 .. +0x15B
    long  m_texture[2];    // +0x15C fire3.tf, +0x160 fire4.tf
    dword m_164;           // +0x164
    long  m_168;           // +0x168 (set by the message pass, gates both passes)
    long  m_16C;           // +0x16C (frame, 0..15, the draw's last argument)
    long  m_170;           // +0x170 (generation, 0..15)
    long  m_174;           // +0x174 (millisecond accumulator)
    float m_178;           // +0x178 (height above m_pos, 0.07f until "up" is read)
    VAPI * m_api;          // +0x17C
    SERVICE * m_service;   // +0x180
};

#endif
