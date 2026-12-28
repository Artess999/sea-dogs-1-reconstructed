#ifndef _FAKEL2_H_
#define _FAKEL2_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"

// Fakel2.dll: the barrel flash that fires from a ship's gun ("fkl" frames of
// the fire1.tf texture). Object 0x194 - the 0x158 base prefix FIRE2 uses,
// then the texture/frame/handles clock at +0x158..+0x16C and the api/service
// pair at +0x188..+0x193. The factory takes no argument:
// ?CreateEntity@@YAPAVEntity@@XZ.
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

// The target node: the texture handle at +0x10 and the 3x4 view matrix at
// +0x84 (row stride 0x10, translation in the fourth column).
struct FAKEL2_TARGET
{
    char pad_00[0x10];  // +0x00 .. +0x0F
    long m_texture;     // +0x10
    char pad_14[0x70];  // +0x14 .. +0x83
    float m_view[12];   // +0x84
};

class FAKEL2 : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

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
    RENDER_NODE *m_node;      // +0x178
    FAKEL2_TARGET *m_target;  // +0x17C
    float *m_matrix;          // +0x180 frame matrix SERVICE::GetTrack returns
    float *m_scale;           // +0x184 first v21 output
    VAPI *m_api;              // +0x188
    SERVICE *m_renderService;  // +0x18C context 2 renderer service
    SOUND_API *m_effectService;  // +0x190 context 3 effect service
};

#endif
