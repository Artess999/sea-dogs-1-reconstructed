#ifndef _FIREPLACE2_H_
#define _FIREPLACE2_H_

#include "d_types.h"
#include "engine_views.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Typed cursor over the type 0x0D / 0x0E payloads starting at message->reserved.
// FirePlace2.dll: the rotated two-triangle "fire2.tf" flame with one mesh node
// and a fade/scale transition driven by message type 0x0D. Object 0x1A4 - the
// shared 0x158 base prefix, then the texture/frame/handles clock, the fade
// fields, the texture offsets, radius/height, the node pointer and the
// api/renderer/sound service triple at +0x198..+0x1A3.
struct FIREPLACE2_STATE
{
    dword unk_00;             // +0x00
    dword m_alphaRamp;        // +0x04
    dword m_depthAlphaScale;  // +0x08
    float m_lightScale;       // +0x0C
    CVECTOR colour;           // +0x10 .. +0x1B
};

// The engine node VAPI/SERVICE v40 resolves a handle to: kind at +0x08,
// position at +0x0C, colour at +0x24..+0x2C and two floats at +0x30/+0x34.

class FIREPLACE2 : public GAME_ENTITY
{
public:
    virtual ~FIREPLACE2();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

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
    RENDER_NODE *m_node;       // +0x194 node pointer
    VAPI *m_api;               // +0x198
    SERVICE *m_renderer;       // +0x19C context 2
    SOUND_API *m_soundService;  // +0x1A0 context 3
};

#endif
