#ifndef _ANIMAL_H_
#define _ANIMAL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Type 0x0E payload (message +0x10): home x and home z.
struct ANIMAL_MESSAGE_0E
{
    float x;  // +0x00 (= message +0x10)
    float z;  // +0x04 (= message +0x14)
};

// Animal.dll: the sea animals (albatross/dolphin/seal) that follow a ship.
// Object 0x1C0 - the same 0x158 base prefix FIRE2 uses (position at +0x140,
// the orientation triple at +0x14C), then the swim clock and drift fields at
// +0x158..+0x1B3 and the api/service pair at +0x1B4..+0x1BF. The factory is
// the argument form: ?CreateEntity@@YAPAVEntity@@PAD@Z.
struct ANIMAL_VEC3
{
    ANIMAL_VEC3()
    {
    }

    ANIMAL_VEC3(float xValue, float yValue, float zValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
    }

    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };

        float asFloat[3];
        dword asDword[3];
    };
};

// SERVICE slot 1 spawns the "seal" decal from the origin the message pass
// stores at +0xB4; the reference passes a copy of the vector by pointer.

class ANIMAL_BASE : public Entity
{
public:
    ANIMAL_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword posX, dword posY, dword posZ, dword angleX, dword angleY, dword angleZ);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018
    char pad_01C[0x04];   // +0x01C .. +0x01F
    dword unk_20;         // +0x020
    char pad_024[0x10];   // +0x024 .. +0x033
    long unk_34;          // +0x034
    char pad_038[0x4C];   // +0x038 .. +0x083
    char unk_84[0x30];    // +0x084 .. +0x0B3
    float m_spawnOrigin[3];  // +0x0B4 .. +0x0BF (the spawn origin "seal" reads)
    char unk_C0[4];          // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];      // +0x0C4 .. +0x103
    dword unk_104[3];        // +0x104 .. +0x10F
    float m_boundsA[3];      // +0x110 .. +0x11B
    float m_boundsB[3];      // +0x11C .. +0x127
    float unk_128[3];        // +0x128 .. +0x133
    float m_radius;          // +0x134
    dword unk_138;           // +0x138
    dword unk_13C;           // +0x13C
    ANIMAL_VEC3 m_pos;    // +0x140 .. +0x14B
    ANIMAL_VEC3 m_angle;  // +0x14C .. +0x157 (y is the swim heading)
};

class ANIMAL : public ANIMAL_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_frameCount;     // +0x158 texture frame count
    dword m_frameClock;     // +0x15C 100 ms clock
    dword m_driftTimer;     // +0x160 drift timer
    dword m_driftInterval;  // +0x164 drift interval
    dword unk_168;          // +0x168 (fixed 2)
    dword unk_16C;          // +0x16C (fixed 1000)
    dword unk_170;          // +0x170
    dword unk_174;          // +0x174
    long m_frame;           // +0x178 current frame, 1-based
    dword unk_17C;          // +0x17C
    float unk_180;          // +0x180 (fixed 100.0f)
    float m_heightTarget;   // +0x184 height target
    float m_headingDrift;   // +0x188 heading drift
    float m_homeX;          // +0x18C home x
    float m_homeZ;          // +0x190 home z
    dword unk_194;          // +0x194
    dword unk_198;          // +0x198
    dword unk_19C;          // +0x19C
    dword unk_1A0;          // +0x1A0
    dword unk_1A4;          // +0x1A4
    dword unk_1A8;          // +0x1A8
    float m_forwardSpeed;   // +0x1AC forward speed
    float m_turnRate;       // +0x1B0 turn rate
    VAPI *m_api;          // +0x1B4
    SERVICE *m_renderService;     // +0x1B8
    SOUND_API *m_secondaryService;  // +0x1BC
};

#endif
