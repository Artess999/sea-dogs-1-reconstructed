#ifndef _FIRE1_H_
#define _FIRE1_H_

#include "d_types.h"
#include "engine_views.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// position, radius, height and angle.
union FIRE1_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FIRE1.dll: the two-triangle "fire2.tf" flame with two attached nodes and a
// "fire_tn" sound. Object 0x1A0 - the shared 0x158 base prefix, then the
// texture/frame/handles clock, the two node handles, the sound handle, the
// animation offsets and the api/renderer/sound service triple at +0x194..+0x19F.
// layout the other billboard modules use.
struct FIRE1_STATE
{
    dword unk_00;     // +0x00
    dword unk_04;     // +0x04
    dword unk_08;     // +0x08
    float unk_0C;     // +0x0C
    float m_colourX;  // +0x10
    float m_colourY;  // +0x14
    float m_colourZ;  // +0x18
};

// The engine node VAPI::v40 resolves a handle to: kind at +0x08, position at
// +0x0C and the five floats at +0x24..+0x34 that Realize animates.

class FIRE1_BASE : public Entity
{
public:
    FIRE1_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ);

    dword m_id;        // +0x004
    dword unk_08;      // +0x008
    dword m_flags;     // +0x00C
    long m_handle;     // +0x010
    dword unk_14;      // +0x014
    dword unk_18;      // +0x018
    char pad_01C[0x04];  // +0x01C .. +0x01F
    dword unk_20;        // +0x020
    char pad_024[0x10];  // +0x024 .. +0x033
    long unk_34;         // +0x034
    char pad_038[0x4C];  // +0x038 .. +0x083
    char unk_84[0x30];   // +0x084 .. +0x0B3
    float unk_B4[3];     // +0x0B4 .. +0x0BF
    char unk_C0[4];      // +0x0C0 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    float unk_110[3];    // +0x110 .. +0x11B
    float unk_11C[3];    // +0x11C .. +0x127
    float unk_128[3];    // +0x128 .. +0x133
    float unk_134;       // +0x134
    dword unk_138;       // +0x138
    dword unk_13C;       // +0x13C
    CVECTOR m_pos;       // +0x140 .. +0x14B
    CVECTOR m_dir;       // +0x14C .. +0x157
};

class FIRE1 : public FIRE1_BASE
{
public:
    virtual ~FIRE1()
    {
        if (m_soundHandle >= 0)
            m_soundService->ControlSound(m_soundHandle, 0);
        if (m_firstNodeHandle >= 0)
            m_renderer->RemoveLight(m_firstNodeHandle);
        if (m_secondNodeHandle >= 0)
            m_renderer->RemoveLight(m_secondNodeHandle);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual dword ProcessMessage(LPBYTE pData);

    char pad_158[4];           // +0x158 .. +0x15B
    long m_textureHandle;      // +0x15C "fire2.tf" texture handle
    long m_frame;              // +0x160 frame 0..15
    long m_firstNodeHandle;    // +0x164 first node handle
    long m_secondNodeHandle;   // +0x168 second node handle
    long m_soundHandle;        // +0x16C "fire_tn" sound handle
    long m_clock;              // +0x170 50 ms clock
    dword m_deltaAccumulator;  // +0x174 delta accumulator
    byte m_ready;              // +0x178 ready flag
    char pad_179[3];           // +0x179 .. +0x17B
    float m_textureOffsetX;    // +0x17C horizontal texture offset
    float m_textureOffsetY;    // +0x180 vertical texture offset
    float m_height;            // +0x184 height from message
    float m_offsetX;           // +0x188 x offset from radius/angle
    float m_offsetZ;           // +0x18C z offset from radius/angle
    RENDER_NODE_UNION *m_secondNode;  // +0x190 second node pointer
    VAPI *m_api;               // +0x194
    SERVICE *m_renderer;       // +0x198 context 2
    SOUND_API *m_soundService;  // +0x19C context 3
};

#endif
