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

struct FIRE1_STATE
{
    dword unk_00;
    dword m_alphaRamp;
    dword m_depthAlphaScale;
    float m_lightScale;
    CVECTOR m_colour;
};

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

    char pad_158[4];
    long m_textureHandle;
    long m_frame;
    long m_firstNodeHandle;
    long m_secondNodeHandle;
    long m_soundHandle;
    long m_clock;
    dword m_deltaAccumulator;
    byte m_ready;
    char pad_179[3];
    float m_textureOffsetX;
    float m_textureOffsetY;
    float m_height;
    float m_offsetX;
    float m_offsetZ;
    RENDER_NODE *m_secondNode;
    VAPI *m_api;
    SERVICE *m_renderer;
    SOUND_API *m_soundService;
};

#endif
