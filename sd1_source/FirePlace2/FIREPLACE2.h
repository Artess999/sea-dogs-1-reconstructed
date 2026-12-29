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

struct FIREPLACE2_STATE
{
    dword unk_00;
    dword m_alphaRamp;
    dword m_depthAlphaScale;
    float m_lightScale;
    CVECTOR colour;
};

class FIREPLACE2 : public GAME_ENTITY
{
public:
    virtual ~FIREPLACE2();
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
    long m_fadeFrames;
    float m_remainingX;
    float m_remainingZ;
    byte m_ready;
    byte m_realizeToggle;
    char pad_182[2];
    float m_textureOffsetX;
    float m_textureOffsetY;
    float m_radius;
    float m_height;
    RENDER_NODE *m_node;
    VAPI *m_api;
    SERVICE *m_renderer;
    SOUND_API *m_soundService;
};

#endif
