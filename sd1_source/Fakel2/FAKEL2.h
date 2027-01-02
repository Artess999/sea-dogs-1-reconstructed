#ifndef _FAKEL2_H_
#define _FAKEL2_H_

#include "d_types.h"
#include "g04_track.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"

class FAKEL2 : public GAME_ENTITY
{
public:
    FAKEL2();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    virtual ~FAKEL2()
    {
        if (m_effectService && m_fireHandle >= 0)
        {
            m_effectService->ControlSound(m_fireHandle, 0);
        }
        if (m_renderService && m_spawnHandle >= 0)
        {
            m_renderService->RemoveLight(m_spawnHandle);
        }
    }

    long m_texture;
    long m_frame;
    long m_spawnHandle;
    long m_fireHandle;
    long m_time;
    byte m_alive;
    char pad_16D[3];
    float unk_170;
    float unk_174;
    RENDER_NODE *m_node;
    GAME_ENTITY *m_target;
    float *m_matrix;
    float *m_scale;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_effectService;
};

#endif
