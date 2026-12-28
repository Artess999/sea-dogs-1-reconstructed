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
#include "game_views.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

class PLAYER;
class FORT_CANNON_GUN;

// One target entry (0x10 bytes) at +0x3650.
struct FORT_CANNON_TARGET
{
    dword id;             // +0x00
    GAME_ENTITY *entity;  // +0x04
    float dist;           // +0x08
    float score;          // +0x0C
};

// Render node returned by the context-2 service (v38/v40).

// Fort logic objects use the shared 0xA60 PLAYER layout.

// The 0x2C-byte embedded gun slot at +0x174 (four of them).
class FORT_CANNON_GUN
{
public:
    FORT_CANNON_GUN();
    virtual ~FORT_CANNON_GUN();

    void Launch(float x, float y, float z, float vx, float vy, float vz);
    void Update(dword delta);

    dword unk_04;         // +0x04
    dword unk_08;         // +0x08
    dword unk_0C;         // +0x0C
    CVECTOR m_velocity;   // +0x10 .. +0x1B
    long m_handle;        // +0x1C
    int m_timer;          // +0x20
    RENDER_NODE *m_node;  // +0x24
    SERVICE *m_service;   // +0x28
};

// The localized INI path helper (0x700 bytes), copies the LOCALIZED_PATH shape.

// Typed cursor over the message payload at MESSAGE::reserved (+0x10).
// Standard 11-slot entity base (0x158 bytes), same shape as GAME_ENTITY.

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

    float m_halfGravity;                    // +0x158 gravity / 2
    byte m_startEventSent;                  // +0x15C one-shot event flag
    VAPI *m_api;                            // +0x160
    SERVICE *m_renderService;               // +0x164
    SOUND_API *m_soundService;              // +0x168
    long m_explosionId;                     // +0x16C explosion_x id
    PLAYER *m_worldFort;                    // +0x170
    FORT_CANNON_GUN m_guns[4];              // +0x174 .. +0x223
    LOCALIZED_PATH *m_path;                 // +0x224
    int m_started;                          // +0x228 started flag
    FORT_CANNON_SHOT m_shots[128];          // +0x22C .. +0x362B
    int m_shotCount;                        // +0x362C
    char m_name[0x20];                      // +0x3630 .. +0x364F
    FORT_CANNON_TARGET m_targets[256];      // +0x3650 .. +0x464F
    int m_targetCount;                      // +0x4650
    FORT_CANNON_TARGET *m_candidates[256];  // +0x4654 .. +0x4A53
    int m_shotInterval;                     // +0x4A54
    int m_shotSpread;                       // +0x4A58
    byte m_destroyed;                       // +0x4A5C destroyed flag
    float m_falloffScale;                   // +0x4A60
};

#endif
