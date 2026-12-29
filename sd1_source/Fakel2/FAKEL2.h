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

struct FAKEL2_FRAME
{
    char pad_00[0x14];
    float x;
    float y;
    float z;
    char pad_20[0x04];
    char name[4];
    char pad_28[0x2C];
    float matrix[16];
};

struct FAKEL2_TARGET
{
    char pad_00[0x10];
    long m_texture;
    char pad_14[0x70];
    float m_view[12];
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

    long m_texture;
    long m_frame;
    long m_spawnHandle;
    long m_fireHandle;
    long m_clock;
    byte m_alive;
    char pad_16D[3];
    float unk_170;
    float unk_174;
    RENDER_NODE *m_node;
    FAKEL2_TARGET *m_target;
    float *m_matrix;
    float *m_scale;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_effectService;
};

#endif
