#ifndef _FAKEL_H_
#define _FAKEL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): the spawn position.
struct FAKEL_MESSAGE_0E
{
    float x;                // +0x00 (= message +0x10)
    float y;                // +0x04 (= message +0x14)
    float z;                // +0x08 (= message +0x18)
};

// FAKEL.dll: a flame billboard. Like FIRE, two classes: the default base (the
// nine Entity slots plus the two value setters, object prefix 0x158) and the
// instance the factory returns (overrides Init, Realize, f4 and ProcessMessage,
// object 0x178). The flame is a single textured quad at the base position, the
// frame index stepping through a 4x4 texture grid.
struct FAKEL_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

class FAKEL_BASE : public Entity
{
public:
    FAKEL_BASE();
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
    char  pad0[0x18];      // +0x01C .. +0x033
    long  m_34;            // +0x034
    char  pad1[0x4C];      // +0x038 .. +0x083
    char  m_84[0x40];      // +0x084 .. +0x0C3
    char  pad2[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    FAKEL_VEC3 m_pos;      // +0x140 .. +0x14B
    FAKEL_VEC3 m_dir;      // +0x14C .. +0x157
};

class FAKEL : public FAKEL_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    char  m_158;           // +0x158 (byte)
    long  m_15C;           // +0x15C texture index, -1 when the load failed
    long  m_160;           // +0x160 active flag, set by the 0x0E message
    long  m_164;           // +0x164 texture frame 0..15
    long  m_168;           // +0x168 frame clock, 0..0x64
    float m_16C;           // +0x16C vertical offset, 0.07
    void * m_170;          // +0x170 the api
    SERVICE * m_174;       // +0x174 the drawing service
};

#endif
