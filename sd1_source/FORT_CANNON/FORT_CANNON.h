#ifndef _FORT_CANNON_H_
#define _FORT_CANNON_H_

#include "engine_config.h"
#include "d_types.h"
#include "path.h"
#include "engine_views.h"
#include "cvector.h"
#include "shot_data.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define FORT_CANNON_GUN_COUNT 4
#define FORT_CANNON_TARGET_COUNT 256
#define FORT_CANNON_SHOT_COUNT 128

#define FORT_CANNON_NAME_CAPACITY 32

#define FORT_CANNON_DEFAULT_STRING_CAPACITY 28

class PLAYER;
class FORT_CANNON_GUN;

struct FORT_CANNON_TARGET
{
    dword id;
    GAME_ENTITY *entity;
    float dist;
    float score;
};

class FORT_CANNON_GUN
{
public:
    FORT_CANNON_GUN();
    virtual ~FORT_CANNON_GUN();

    void Launch(float x, float y, float z, float vx, float vy, float vz);
    void Update(dword delta);

    dword unk_04;
    dword unk_08;
    dword unk_0C;
    CVECTOR m_velocity;
    long m_handle;
    int m_timer;
    RENDER_NODE *m_node;
    SERVICE *m_service;
};

class FORT_CANNON : public GAME_ENTITY
{
public:
    FORT_CANNON();
    virtual ~FORT_CANNON();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    dword SpawnShot(CVECTOR pos, CVECTOR angles, dword extra);
    void FireShot(int shotIndex, float *targetPos);
    int SelectTarget(int shotIndex, float *outPos);
    void ApplyDamage(float damage, CVECTOR pos, dword sourceId, dword targetId);
    void DistributeShots();
    dword AddTarget(dword id);

    float m_halfGravity;
    byte m_startEventSent;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    long m_explosionId;
    PLAYER *m_worldFort;
    FORT_CANNON_GUN m_guns[FORT_CANNON_GUN_COUNT];
    LOCALIZED_PATH *m_path;
    int m_started;
    FORT_CANNON_SHOT m_shots[FORT_CANNON_SHOT_COUNT];
    int m_shotCount;
    char m_name[FORT_CANNON_NAME_CAPACITY];
    FORT_CANNON_TARGET m_targets[FORT_CANNON_TARGET_COUNT];
    int m_targetCount;
    FORT_CANNON_TARGET *m_candidates[FORT_CANNON_TARGET_COUNT];
    int m_shotInterval;
    int m_shotSpread;
    byte m_destroyed;
    float m_falloffScale;
};

#endif
