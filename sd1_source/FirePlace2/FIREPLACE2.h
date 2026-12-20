#ifndef _FIREPLACE2_H_
#define _FIREPLACE2_H_

#include "d_types.h"
#include "engine_views.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Typed cursor over the type 0x0D / 0x0E payloads starting at message->reserved.
union FIREPLACE2_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// FirePlace2.dll: the rotated two-triangle "fire2.tf" flame with one mesh node
// and a fade/scale transition driven by message type 0x0D. Object 0x1A4 - the
// shared 0x158 base prefix, then the texture/frame/handles clock, the fade
// fields, the texture offsets, radius/height, the node pointer and the
// api/renderer/sound service triple at +0x198..+0x1A3.
struct FIREPLACE2_STATE
{
    dword unk_00;       // +0x00
    dword unk_04;       // +0x04
    dword unk_08;       // +0x08
    float unk_0C;       // +0x0C
    VEC3_UNION colour;  // +0x10 .. +0x1B
};

// The engine node VAPI/SERVICE v40 resolves a handle to: kind at +0x08,
// position at +0x0C, colour at +0x24..+0x2C and two floats at +0x30/+0x34.

class FIREPLACE2_BASE : public Entity
{
public:
    FIREPLACE2_BASE();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword posX, dword posY, dword posZ, dword dirX, dword dirY, dword dirZ);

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
    VEC3_UNION m_pos;  // +0x140 .. +0x14B
    VEC3_UNION m_dir;  // +0x14C .. +0x157 (y at +0x150 is the angle)
};

class FIREPLACE2 : public FIREPLACE2_BASE
{
public:
    virtual ~FIREPLACE2();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    char pad_158[4];           // +0x158 .. +0x15B
    long m_textureHandle;      // +0x15C "fire2.tf" texture handle
    long m_frame;              // +0x160 frame 0..15
    long m_firstNodeHandle;    // +0x164 first node handle (init -1, unused)
    long m_secondNodeHandle;   // +0x168 second node handle
    long m_soundHandle;        // +0x16C sound service handle (never initialised in Init)
    long m_clock;              // +0x170 50 ms clock
    long m_fadeFrames;         // +0x174 fade frame count
    float m_remainingX;        // +0x178 remaining x offset
    float m_remainingZ;        // +0x17C remaining z offset
    byte m_ready;              // +0x180 ready flag
    byte m_realizeToggle;      // +0x181 Realize toggle
    char pad_182[2];           // +0x182 .. +0x183
    float m_textureOffsetX;    // +0x184 horizontal texture offset
    float m_textureOffsetY;    // +0x188 vertical texture offset
    float m_radius;            // +0x18C radius
    float m_height;            // +0x190 height
    RENDER_NODE_UNION *m_node;  // +0x194 node pointer
    VAPI *m_api;               // +0x198
    SERVICE *m_renderer;       // +0x19C context 2
    SOUND_API *m_soundService;  // +0x1A0 context 3
};

#endif
