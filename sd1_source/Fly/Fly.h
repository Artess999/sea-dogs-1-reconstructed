#ifndef _FLY_H_
#define _FLY_H_

#include "d_types.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define FLY_PARTICLE_COUNT 32

struct FLY_PARTICLE
{
    float x, y, z;
    float phaseCoeff0;
    float phaseCoeff1;
    float phaseCoeff2;
};

class FLY : public GAME_ENTITY
{
public:
    FLY();
    virtual ~FLY()
    {
        if (m_count > 0 && m_particleService)
        {
            m_particleService->ControlSound((dword)m_count, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char m_drawAllowed;
    long m_texture;
    long m_count;
    long m_elapsedTime;
    float m_distanceSquared;
    FLY_PARTICLE m_particles[FLY_PARTICLE_COUNT];
    VAPI *m_api;
    SERVICE *m_service;
    SOUND_API *m_particleService;
    ENGINE_CAMERA_RECORD *m_node;
};

#endif
