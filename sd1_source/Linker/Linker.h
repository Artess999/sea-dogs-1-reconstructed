#ifndef _LINKER_H_
#define _LINKER_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// LINKER.dll: a pivot that keeps one node attached to another node's matrix.
// Two classes, as in MODEL: the default base (the 9 Entity slots plus the two
// value setters, object prefix 0x158) and the instance the factory returns
// (overrides Init, Realize and ProcessMessage, object 0x178).
struct LINKER_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// The matrix the service returns from slot 0x54: a 3x3 at +0x54 (row stride
// 0x10) and the translation at +0x84.
struct LINKER_MATRIX
{
    char  pad0[0x54];
    float m00, m01, m02;   // +0x54
    char  pad1[4];
    float m10, m11, m12;   // +0x64
    char  pad2[4];
    float m20, m21, m22;   // +0x74
    char  pad3[4];
    float x, y, z;         // +0x84
};

// The engine node vapi slot 0xA0 resolves: its texture/frame id at +0x10.
struct LINKER_NODE
{
    char  pad0[0x10];      // +0x00 .. +0x0F
    dword m_10;            // +0x10
};

// The 0x0E message payload: five dwords at message +0x10.
struct LINKER_MESSAGE
{
    dword reserved;        // +0x00 (= message +0x10)
    dword value0;          // +0x04 (= message +0x14)
    LINKER_VEC3 pos;       // +0x08 (= message +0x18)
};

class LINKER_BASE : public Entity
{
public:
    LINKER_BASE();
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
    LINKER_VEC3 m_pos;     // +0x140 .. +0x14B
    LINKER_VEC3 m_dir;     // +0x14C .. +0x157
};

class LINKER : public LINKER_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

    void Update();

    dword m_158;           // +0x158
    long  m_15C;           // +0x15C
    dword m_160;           // +0x160
    LINKER_VEC3 m_164;     // +0x164 .. +0x16F
    void * m_170;          // +0x170
    SERVICE * m_174;       // +0x174
};

#endif
