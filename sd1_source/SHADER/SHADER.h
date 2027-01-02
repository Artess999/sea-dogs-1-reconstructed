#ifndef _SHADER_H_
#define _SHADER_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define SHADER_LAYOUT_GAP_BYTES 12

class SHADER : public GAME_ENTITY
{
public:
    SHADER();
    virtual ~SHADER()
    {
        if (m_material)
        {
            m_material->SetMasterVolume(1.0f);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword frameDelta, long);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_target;
    dword m_applyAlpha;
    long m_endFrame;
    long m_currentFrame;
    float m_levelRatio;
    float m_levelBase;
    float m_levelScale;
    float m_alpha;
    float m_alphaBase;
    float m_alphaScale;
    byte unk_180[SHADER_LAYOUT_GAP_BYTES];
    VAPI *m_api;
    SERVICE *m_render;
    SOUND_API *m_material;
};

#endif
