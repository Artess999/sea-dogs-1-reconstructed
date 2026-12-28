#ifndef _FIRE1_H_
#define _FIRE1_H_

#include "d_types.h"
#include "engine_views.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Typed cursor over the type 0x0E payload starting at message->reserved:
// position, radius, height and angle.
// FIRE1.dll: the two-triangle "fire2.tf" flame with two attached nodes and a
// "fire_tn" sound. Object 0x1A0 - the shared 0x158 base prefix, then the
// texture/frame/handles clock, the two node handles, the sound handle, the
// animation offsets and the api/renderer/sound service triple at +0x194..+0x19F.
// layout the other billboard modules use.
struct FIRE1_STATE
{
    dword unk_00;             // +0x00
    dword m_alphaRamp;        // +0x04
    dword m_depthAlphaScale;  // +0x08
    float m_lightScale;       // +0x0C
    CVECTOR m_colour;         // +0x10 .. +0x1B
};

// The engine node VAPI::v40 resolves a handle to: kind at +0x08, position at
// +0x0C and the five floats at +0x24..+0x34 that Realize animates.

class FIRE1 : public GAME_ENTITY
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

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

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
    RENDER_NODE *m_secondNode;  // +0x190 second node pointer
    VAPI *m_api;               // +0x194
    SERVICE *m_renderer;       // +0x198 context 2
    SOUND_API *m_soundService;  // +0x19C context 3
};

#endif
