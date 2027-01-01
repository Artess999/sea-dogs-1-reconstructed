#ifndef _FISH_H_
#define _FISH_H_

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "d_types.h"
#include "camera.h"
#include "engine_views.h"
#include "sea_entity.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define FISH_GROUP_CAPACITY 16
#define FISH_GROUP_UNIT_CAPACITY 1
#define FISH_UNIT_CAPACITY 16
class FISH_UNIT
{
public:
    FISH_UNIT();
    virtual ~FISH_UNIT();

    void Update(float delta);
    void MakeMatrix(float *matrix);

    bool m_visible;
    char pad_005[3];
    float m_x;
    float m_y;
    float m_z;
    float m_roll;
    float m_yaw;
    float m_pitch;
    float m_yawVel;
    float m_pitchVel;
    float m_speed;
};

class FISH_GROUP
{
public:
    FISH_GROUP();
    virtual ~FISH_GROUP();

    void Add(FISH_UNIT *unit);
    void Init(float x, float z);
    void Clear();
    void AddForce(FISH_GROUP *other);
    void Update(float x, float z, float delta);

    int m_count;
    FISH_UNIT *m_units[FISH_GROUP_UNIT_CAPACITY];
    float m_x;
    float m_y;
    float m_z;
    float m_vx;
    float m_vz;
    float m_wanderX;
    float m_wanderZ;
    float m_yOffset;
    float m_forceX;
    float m_forceZ;
};

class FISH : public Entity, public ENTITY_BASE_FIELDS
{
public:
    FISH();
    virtual ~FISH();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);

    bool Spawn();

    VAPI *m_api;
    SERVICE *m_renderer;
    SEA *m_sea;
    long m_handle;
    dword m_spawnTimer;
    byte m_schoolActive;
    char pad_099[3];
    FISH_GROUP m_groups[FISH_GROUP_CAPACITY];
    FISH_UNIT m_units[FISH_UNIT_CAPACITY];
    dword m_groupCount;
    dword m_unitCount;
};

#endif
