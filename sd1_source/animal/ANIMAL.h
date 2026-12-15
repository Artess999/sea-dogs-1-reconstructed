#ifndef _ANIMAL_H_
#define _ANIMAL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): home x and home z.
struct ANIMAL_MESSAGE_0E
{
    float x;                // +0x00 (= message +0x10)
    float z;                // +0x04 (= message +0x14)
};

// Animal.dll: the sea animals (albatross/dolphin/seal) that follow a ship.
// Object 0x1C0 - the same 0x158 base prefix FIRE2 uses (position at +0x140,
// the orientation triple at +0x14C), then the swim clock and drift fields at
// +0x158..+0x1B3 and the api/service pair at +0x1B4..+0x1BF. The factory is
// the argument form: ?CreateEntity@@YAPAVEntity@@PAD@Z.
struct ANIMAL_VEC3
{
    ANIMAL_VEC3() {}
    ANIMAL_VEC3(float ax, float ay, float az)
    {
        x = ax;
        y = ay;
        z = az;
    }

    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// SERVICE slot 1 spawns the "seal" decal from the origin the message pass
// stores at +0xB4; the reference passes a copy of the vector by pointer.

class ANIMAL_BASE : public Entity
{
public:
    ANIMAL_BASE();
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
    float m_B4[3];         // +0x0B4 .. +0x0BF (the spawn origin "seal" reads)
    char  m_C0[4];         // +0x0C0 .. +0x0C3
    char  pad3[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];        // +0x104 .. +0x10F
    float m_110[3];        // +0x110 .. +0x11B
    float m_11C[3];        // +0x11C .. +0x127
    float m_128[3];        // +0x128 .. +0x133
    float m_134;           // +0x134
    dword m_138;           // +0x138
    dword m_13C;           // +0x13C
    ANIMAL_VEC3 m_pos;     // +0x140 .. +0x14B
    ANIMAL_VEC3 m_angle;   // +0x14C .. +0x157 (y is the swim heading)
};

class ANIMAL : public ANIMAL_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_158;           // +0x158 texture frame count
    dword m_15C;           // +0x15C 100 ms clock
    dword m_160;           // +0x160 drift timer
    dword m_164;           // +0x164 drift interval
    dword m_168;           // +0x168 (fixed 2)
    dword m_16C;           // +0x16C (fixed 1000)
    dword m_170;           // +0x170
    dword m_174;           // +0x174
    long  m_178;           // +0x178 current frame, 1-based
    dword m_17C;           // +0x17C
    float m_180;           // +0x180 (fixed 100.0f)
    float m_184;           // +0x184 height target
    float m_188;           // +0x188 heading drift
    float m_18C;           // +0x18C home x
    float m_190;           // +0x190 home z
    dword m_194;           // +0x194
    dword m_198;           // +0x198
    dword m_19C;           // +0x19C
    dword m_1A0;           // +0x1A0
    dword m_1A4;           // +0x1A4
    dword m_1A8;           // +0x1A8
    float m_1AC;           // +0x1AC forward speed
    float m_1B0;           // +0x1B0 turn rate
    VAPI * m_api;          // +0x1B4
    SERVICE * m_service1;  // +0x1B8
    SERVICE * m_service2;  // +0x1BC
};

#endif
