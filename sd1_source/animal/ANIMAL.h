#ifndef _ANIMAL_H_
#define _ANIMAL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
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
// Object 0x1C0 - the shared 0x158 GAME_ENTITY base (position at +0x140,
// the orientation triple at +0x14C), then the swim clock and drift fields at
// +0x158..+0x1B3 and the api/service pair at +0x1B4..+0x1BF. The factory is
// the argument form: ?CreateEntity@@YAPAVEntity@@PAD@Z.
// SERVICE slot 1 spawns the "seal" decal from the origin the message pass
// stores at +0xB4; the reference passes a copy of the vector by pointer.

class ANIMAL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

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
