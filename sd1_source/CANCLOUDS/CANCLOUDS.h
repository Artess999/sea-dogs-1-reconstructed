#ifndef _CANCLOUDS_H_
#define _CANCLOUDS_H_

#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "engine_views.h"
#include "coordinator.h"

struct CANCLOUDS_PARTICLE
{
    float x;
    float y;
    float z;
    long limit;
    dword counter;
    float vx;
    float vy;
    float vz;
    dword flags;
    float scale;
    float grow;
    float ratio;
};

union CANCLOUDS_HEAD_STORAGE
{
    MESSAGE_HEAD head;

    struct
    {
        dword id;
        float angle;
        dword source;
        dword command;
    } fields;
};

class CANCLOUDS : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    float m_windX;
    float m_windZ;
    float m_offsetX;
    float m_offsetY;
    float m_offsetZ;
    float m_directionX;
    float m_directionY;
    float m_directionZ;
    float unk_A4;
    long m_lifetimeBudget;
    float m_spawnAccumulator;
    CANCLOUDS_PARTICLE m_particle[20];
    VAPI *m_api;
    SERVICE *m_renderer;
    COORDINATOR *m_node;
};

#endif
