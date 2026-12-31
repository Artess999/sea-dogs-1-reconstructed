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

struct ANIMAL_POSITION_MESSAGE
{
    float x;
    float z;
};

class ANIMAL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_frameCount;
    dword m_frameClock;
    dword m_driftTimer;
    dword m_driftInterval;
    dword unk_168;
    dword unk_16C;
    dword unk_170;
    dword unk_174;
    long m_frame;
    dword unk_17C;
    float unk_180;
    float m_heightTarget;
    float m_headingDrift;
    float m_homeX;
    float m_homeZ;
    dword unk_194;
    dword unk_198;
    dword unk_19C;
    dword unk_1A0;
    dword unk_1A4;
    dword unk_1A8;
    float m_forwardSpeed;
    float m_turnRate;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_secondaryService;
};

#endif
