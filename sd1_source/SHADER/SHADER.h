#ifndef _SHADER_H_
#define _SHADER_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

// Cursor over the MESSAGE reserved payload words.
// GAME_ENTITY: the value holder and the second half of the fade protocol. The
// class declares no destructor, so the shared Entity ??_G serves both tables
// and the derived class's destructor goes straight to the Entity vptr.

// SHADER.dll: the screen overlay/veil. Init takes the engine interface, grabs
// the renderer (context 2) and the material (context 3), builds the full-screen
// quad from the screen size, loads the white fill texture and copies the
// interface descriptor. ProcessMessage type 0x0D starts a fade (target, flag,
// frame count) and 0x4046 seeks it; f4 advances it, writes the grey level into
// the five faces and draws the quad twice; when the fade is exhausted it sends
// event 12 back to the engine. Object size 0x198.
class SHADER : public GAME_ENTITY
{
public:
    virtual ~SHADER()
    {
        m_material->SetMasterVolume(1.0f);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword frameDelta, long);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_target;       // +0x158 fade target direction
    dword m_applyAlpha;   // +0x15C apply the alpha ramp to the material
    long m_endFrame;      // +0x160 fade length in frames
    long m_currentFrame;  // +0x164 current fade frame
    float m_levelRatio;   // +0x168 current grey level ratio
    float m_levelBase;    // +0x16C grey level ramp base
    float m_levelScale;   // +0x170 grey level ramp scale
    float m_alpha;        // +0x174 current alpha
    float m_alphaBase;    // +0x178 alpha ramp base
    float m_alphaScale;   // +0x17C alpha ramp scale
    char pad_180[0x0C];   // +0x180 .. +0x18B
    VAPI *m_api;          // +0x18C
    SERVICE *m_render;    // +0x190, context 2
    SOUND_API *m_material;  // +0x194, context 3
};

#endif
