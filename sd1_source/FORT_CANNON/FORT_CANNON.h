#ifndef _FORT_CANNON_H_
#define _FORT_CANNON_H_

#include "engine_config.h"
#include "d_types.h"
#include "path.h"
#include "engine_views.h"
#include "cvector.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

class PLAYER;
struct FORT_CANNON_ENTITY;
struct FORT_CANNON_GUN_INFO;
class FORT_CANNON_GUN;

struct FORT_CANNON_SHOT
{
    CVECTOR pos;          // +0x00 .. +0x0B
    float m_pitch;        // +0x0C
    float m_yaw;          // +0x10 (aim yaw)
    float m_roll;         // +0x14
    float m_yawSin;       // +0x18 sin(m_yaw)
    float m_yawCos;       // +0x1C cos(m_yaw)
    int m_timer;          // +0x20
    float m_health;       // +0x24
    float m_heights[16];  // +0x28 .. +0x67
};

// One target entry (0x10 bytes) at +0x3650.
struct FORT_CANNON_TARGET
{
    dword id;                    // +0x00
    FORT_CANNON_ENTITY *entity;  // +0x04
    float dist;                  // +0x08
    float score;                 // +0x0C
};

// Render node returned by the context-2 service (v38/v40).

// Entity returned by the engine API (v40). Only touched fields are named.
struct FORT_CANNON_ENTITY
{
    byte unk_00[0x50];       // +0x00 .. +0x4F
    PLAYER *m_fort;          // +0x50
    byte unk_54[0x60];       // +0x54 .. +0xB3
    float m_x;               // +0xB4
    float m_y;               // +0xB8
    float m_z;               // +0xBC
    byte unk_C0[0x54];       // +0xC0 .. +0x113
    float m_minY;            // +0x114
    byte unk_118[0x08];      // +0x118 .. +0x11F
    float m_maxY;            // +0x120
    byte unk_124[0x10];      // +0x124 .. +0x133
    float m_radius;          // +0x134
};

// Entity descriptor returned by API v39(index) in Init.
struct FORT_CANNON_GUN_INFO
{
    dword unk_00;       // +0x00
    dword id;           // +0x04
    byte unk_08[0x38];  // +0x08 .. +0x3F
    byte flags;         // +0x40
};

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
// Standard 11-slot entity base (0x158 bytes), same shape as FORT_BASE.
class FORT_CANNON_BASE : public Entity
{
public:
    FORT_CANNON_BASE();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;              // +0x004
    dword unk_08;            // +0x008
    dword m_flags;           // +0x00C
    long m_handle;           // +0x010
    dword unk_14;            // +0x014
    dword unk_18;            // +0x018
    char pad_01C[0x0C];      // +0x01C .. +0x027
    dword unk_28;            // +0x028
    char pad_02C[0x08];      // +0x02C .. +0x033
    dword m_ownerId;         // +0x034
    char pad_038[0x08];      // +0x038 .. +0x03F
    dword unk_40;            // +0x040
    char pad_044[0x0C];      // +0x044 .. +0x04F
    PLAYER *m_fort;          // +0x050
    char pad_054[0x30];        // +0x054 .. +0x083
    float m_matrix[16];      // +0x084 .. +0x0C3
    char pad_0C4[0x40];      // +0x0C4 .. +0x103
    float m_baseAngles[3];   // +0x104 .. +0x10F
    char pad_110[0x30];      // +0x110 .. +0x13F
    float m_value[6];        // +0x140 .. +0x157
};

class FORT_CANNON : public FORT_CANNON_BASE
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
