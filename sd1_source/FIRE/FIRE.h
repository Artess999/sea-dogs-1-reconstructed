#ifndef _FIRE_H_
#define _FIRE_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define FIRE_PARTICLE_COUNT 50

struct FIRE_PARTICLE
{
    CVECTOR pos;
    dword lifetime;
    dword age;
    float lifeRatio;
    CVECTOR velocity;
};

class FIRE : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    char pad_158[0x10];
    long m_timer;
    float m_spawnFraction;
    FIRE_PARTICLE m_particles[FIRE_PARTICLE_COUNT];
    VAPI *m_api;
    SERVICE *m_service;
};

#endif
