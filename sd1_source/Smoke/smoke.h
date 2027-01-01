#ifndef _SMOKE_H_
#define _SMOKE_H_

#define SMOKE_FIRE_PHASE_COUNT 4

#include "d_types.h"
#include "face.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "log.h"
#include "ui_globals.h"

#define SMOKE_FACE_COUNT 16
#define SMOKE_PARTICLE_COUNT 32
#define SMOKE_CONTAINER_CAPACITY 32

extern SOUND_API *g_soundService;

class CFireFort
{
public:
    CFireFort();
    virtual ~CFireFort();

    void Init(float extentX, float extentZ, float duration, long flags);
    void Reset();
    void Update(float x, float y, float z, int delta);
    void SetUV(int quadIndex, int frameIndex);
    void Prepare(float x, float y, float z);
    void SetQuad(int quadIndex, float baseX, float baseY, float baseZ, float topX, float topY, float topZ);
    void Draw(SERVICE *service);

    union SMOKE_TIME
    {
        float floatValue;
        dword dwordValue;
    };

    SMOKE_TIME m_elapsed;
    SMOKE_TIME m_duration;
    float m_invDuration;
    float m_phase[SMOKE_FIRE_PHASE_COUNT];
    TEXTURED_VERTEX3 m_faces[SMOKE_FACE_COUNT];
    float m_extentX;
    float m_extentZ;
    long m_flags;
    long m_handle;
    byte m_started;
    byte m_pad231[3];
};

struct SMOKE_PARTICLE
{
    float life;
    float lifeSpeed;
    float x;
    float y;
    float z;
    float ctrlX;
    float ctrlY;
    float ctrlZ;
    float targetX;
    float targetY;
    float targetZ;
    float alphaCtrl;
    float alphaStart;
    float frame;
    float size;
    float sizeSpeed;
    byte flag;
    byte pad[3];
};

class CSmoke
{
public:
    CSmoke();
    virtual ~CSmoke();

    void Init(float x, float y, float z, int duration, float *matrix, long flags, dword countdown, float fireExtentX,
              float fireExtentZ);
    void Transform(float *matrix);
    void Update(dword delta, float angle, float radius);
    void Draw(SERVICE *service);
    byte SpawnParticle(int particleIndex, float sinOffset, float cosOffset);

    bool IsActive()
    {
        return m_active != 0;
    }

    void Kill()
    {
        m_active = 0;
        m_fire.Reset();
    }

    byte m_active;
    byte m_pad05[3];
    float m_duration;
    float m_invDuration;
    float m_elapsed;
    byte m_parity;
    byte m_pad15[3];
    dword m_countdown;
    float m_localX;
    float m_localY;
    float m_localZ;
    float m_worldX;
    float m_worldY;
    float m_worldZ;
    SMOKE_PARTICLE m_particles[SMOKE_PARTICLE_COUNT];
    float m_fade;
    float m_size;
    CFireFort m_fire;
    dword m_spawnAccum;
    long m_texture;
};

class CSmokeContainer : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE data);

    CSmoke m_smoke[SMOKE_CONTAINER_CAPACITY];
    VAPI *m_api;
    SERVICE *m_service;
    COORDINATOR *m_coord;
};

#endif
