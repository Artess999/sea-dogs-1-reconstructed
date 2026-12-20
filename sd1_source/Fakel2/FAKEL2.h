#ifndef _FAKEL2_H_
#define _FAKEL2_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Fakel2.dll: the barrel flash that fires from a ship's gun ("fkl" frames of
// the fire1.tf texture). Object 0x194 - the 0x158 base prefix FIRE2 uses,
// then the texture/frame/handles clock at +0x158..+0x16C and the api/service
// pair at +0x188..+0x193. The factory takes no argument:
// ?CreateEntity@@YAPAVEntity@@XZ.
struct FAKEL2_VEC3
{
    FAKEL2_VEC3()
    {
    }

    FAKEL2_VEC3(float ax, float ay, float az)
    {
        x = ax;
        y = ay;
        z = az;
    }

    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };

        float f[3];
        dword bits[3];
    };
};

// The frame record SERVICE::GetTrack fills: the position at +0x14, the frame name
// at +0x24 and the 4x4 matrix at +0x54.
struct FAKEL2_FRAME
{
    char pad_00[0x14];  // +0x00 .. +0x13
    float x;            // +0x14
    float y;            // +0x18
    float z;            // +0x1C
    char pad_20[0x04];  // +0x20 .. +0x23
    char name[4];       // +0x24
    char pad_28[0x2C];  // +0x28 .. +0x53
    float matrix[16];   // +0x54
};

// The engine node VAPI::v40 returns: the spawned flash writes the kind, the
// position and the colour triple, and f4 moves it every pass.
struct FAKEL2_NODE
{
    char pad_00[0x08];     // +0x00 .. +0x07
    dword m_kind;          // +0x08
    FAKEL2_VEC3 m_pos;     // +0x0C
    char pad_18[0x0C];     // +0x18 .. +0x23
    FAKEL2_VEC3 m_colour;  // +0x24 r/g/b
    float m_scale;         // +0x30
    float m_exponent;      // +0x34
};

// The target node: the texture handle at +0x10 and the 3x4 view matrix at
// +0x84 (row stride 0x10, translation in the fourth column).
struct FAKEL2_TARGET
{
    char pad_00[0x10];  // +0x00 .. +0x0F
    dword m_texture;    // +0x10
    char pad_14[0x70];  // +0x14 .. +0x83
    float m_view[12];   // +0x84
};

class FAKEL2_BASE : public Entity
{
public:
    FAKEL2_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;           // +0x004
    dword unk_08;         // +0x008
    dword m_flags;        // +0x00C
    long m_handle;        // +0x010 (base handle, -1 until a subclass sets it)
    dword unk_14;         // +0x014
    dword unk_18;         // +0x018
    char pad_01C[0x04];   // +0x01C .. +0x01F
    dword unk_20;         // +0x020
    char pad_024[0x10];   // +0x024 .. +0x033
    long unk_34;          // +0x034
    char pad_038[0x4C];   // +0x038 .. +0x083
    char m_matrix[0x30];  // +0x084 .. +0x0B3
    float m_origin[3];    // +0x0B4 .. +0x0BF
    char unk_C0[4];       // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F
    float m_boundsA[3];   // +0x110 .. +0x11B
    float m_boundsB[3];   // +0x11C .. +0x127
    float unk_128[3];     // +0x128 .. +0x133
    float m_radius;       // +0x134
    dword unk_138;        // +0x138
    dword unk_13C;        // +0x13C
    FAKEL2_VEC3 m_pos;    // +0x140 .. +0x14B
    FAKEL2_VEC3 m_angle;  // +0x14C .. +0x157
};

class FAKEL2 : public FAKEL2_BASE
{
public:
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    virtual ~FAKEL2()
    {
        if (m_fireHandle >= 0)
            m_effectService->ControlSound(m_fireHandle, 0);
        if (m_spawnHandle >= 0)
            m_renderService->RemoveLight(m_spawnHandle);
    }

    long m_texture;           // +0x158 "fire1.tf" handle
    long m_frame;             // +0x15C texture frame, 0..15
    long m_spawnHandle;       // +0x160 SERVICE::AddLight handle
    long m_fireHandle;        // +0x164 SOUND_API::PlaySoundByName "fire_fkl" handle
    long m_clock;             // +0x168 100 ms clock
    byte m_alive;             // +0x16C gates f4
    char pad_16D[3];          // +0x16D .. +0x16F
    float unk_170;            // +0x170 (fixed 0.25)
    float unk_174;            // +0x174 (fixed 0.25)
    FAKEL2_NODE *m_node;      // +0x178
    FAKEL2_TARGET *m_target;  // +0x17C
    float *m_matrix;          // +0x180 frame matrix SERVICE::GetTrack returns
    float *m_scale;           // +0x184 first v21 output
    VAPI *m_api;              // +0x188
    SERVICE *m_renderService;  // +0x18C context 2 renderer service
    SOUND_API *m_effectService;  // +0x190 context 3 effect service
};

#endif
