#ifndef _FORT_CANNON_H_
#define _FORT_CANNON_H_

#include "d_types.h"
#include "engine_views.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

class FORT_CANNON_DATA;
struct FORT_CANNON_ENTITY;
struct FORT_CANNON_GUN_INFO;
struct FORT_CANNON_GAMEINFO;
class FORT_CANNON_GUN;
class FORT_CANNON_PATH;

struct FORT_CANNON_SHOT
{
    VEC3 pos;             // +0x00 .. +0x0B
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
    FORT_CANNON_DATA *m_fort;  // +0x50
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

// Game info object returned by API v31(); language name at +0x74.
struct FORT_CANNON_GAMEINFO
{
    byte unk_00[0x74];  // +0x00 .. +0x73
    char name[1];       // +0x74 language string
    byte unk_75[0x33];  // +0x75 .. +0xA7
    dword flags;        // +0xA8
};

// Coordinator entity vtable (only GetFloat at +0x2C is called).

// The fort logic/state object at entity +0x50. Layout matches the shared
// 0xA60-byte fort struct; only methods/fields touched here are named.
class FORT_CANNON_DATA
{
public:
    int GetValue(int index);
    int AddValue(int amount);

    byte unk_000[0x84];          // +0x000 .. +0x083
    dword m_levelThreshold;      // +0x084
    dword m_levelChanged;        // +0x088
    byte unk_08C[0x04];          // +0x08C .. +0x08F
    int *m_fortTypes;            // +0x090
    byte unk_094[0x18];          // +0x094 .. +0x0AB
    byte m_stateFlags;           // +0x0AC
    byte unk_0AD[0x7B];          // +0x0AD .. +0x127
    FORT_CANNON_DATA *m_linkedFort;  // +0x128
    byte unk_12C[0x20];          // +0x12C .. +0x14B
    char m_shotHealthBits[0x20];  // +0x14C .. +0x16B
    byte unk_16C[0x0C];          // +0x16C .. +0x177
    byte unk_178[0x20];          // +0x178 .. +0x197
    char unk_198[0x2C];          // +0x198 .. +0x1C3
    dword m_fortKind;            // +0x1C4
    int m_fortIndex;             // +0x1C8
    int m_level;                 // +0x1CC
    int m_accumulatedValue;      // +0x1D0
    byte unk_1D4[0x20C];         // +0x1D4 .. +0x3DF
    int m_bonus;                 // +0x3E0
    byte unk_3E4[0x84];          // +0x3E4 .. +0x467
    dword unk_468[18];           // +0x468 .. +0x4AF
    byte unk_4B0[0x48];          // +0x4B0 .. +0x4F7
    char m_name[0x20];           // +0x4F8 .. +0x517
    dword unk_518;               // +0x518
    dword unk_51C;               // +0x51C
    float m_strength;            // +0x520
    byte unk_524[0x29C];         // +0x524 .. +0x7BF
    int m_extraPenalty;          // +0x7C0
    int m_lastShotIndex;         // +0x7C4
    byte unk_7C8[0x34];          // +0x7C8 .. +0x7FB
    dword targets[16];           // +0x7FC .. +0x83B
    dword m_skills[9];           // +0x83C .. +0x85F
    int m_penalty;               // +0x860
    dword m_bonusFlags;          // +0x864
    byte unk_868[0x1D8];         // +0x868 .. +0xA3F
    FORT_CANNON_DATA *m_linkedForts[6];  // +0xA40 .. +0xA57
    byte unk_A58[0x08];          // +0xA58 .. +0xA5F
};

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
    VEC3 m_velocity;      // +0x10 .. +0x1B
    long m_handle;        // +0x1C
    int m_timer;          // +0x20
    RENDER_NODE *m_node;  // +0x24
    SERVICE *m_service;   // +0x28
};

// The localized INI path helper (0x700 bytes), copies the ISLAND_PATH shape.
class FORT_CANNON_PATH
{
public:
    FORT_CANNON_PATH(const char *file, const char *dir, const char *lang);
    ~FORT_CANNON_PATH();

    int ResolveIni(char *source);
    char *GetKey(const char *key);

    char m_dir[0x100];       // +0x000 .. +0x0FF
    char m_key[0x400];       // +0x100 .. +0x4FF
    char m_ini[0x100];       // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

// Message layouts used by ProcessMessage.
// Payload views relative to MESSAGE::reserved (+0x10).
struct FORT_CANNON_PAYLOAD_0E
{
    dword reserved;  // +0x00 (= message +0x10)
    dword argument;  // +0x04 (= message +0x14)
    VEC3 pos;        // +0x08 .. +0x13 (= message +0x18)
    dword extra;     // +0x14 (= message +0x24)
    VEC3 angles;     // +0x18 .. +0x23 (= message +0x28)
};

struct FORT_CANNON_PAYLOAD_200
{
    float damage;  // +0x00 (= message +0x10)
    dword unk_04;  // +0x04 (= message +0x14)
    VEC3 pos;      // +0x08 .. +0x13 (= message +0x18)
    dword targetId;  // +0x14 (= message +0x24)
    dword sourceId;  // +0x18 (= message +0x28)
};

struct FORT_CANNON_PAYLOAD_CA00
{
    FORT_CANNON_SHOT **out;  // +0x00 (= message +0x10)
};

union FORT_CANNON_PAYLOAD
{
    FORT_CANNON_PAYLOAD_0E m0E;
    FORT_CANNON_PAYLOAD_200 m200;
    FORT_CANNON_PAYLOAD_CA00 mCA00;
};

// Standard 11-slot entity base (0x158 bytes), same shape as FORT_BASE.
class FORT_CANNON_BASE : public Entity
{
public:
    FORT_CANNON_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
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
    FORT_CANNON_DATA *m_fort;  // +0x050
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

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pData);

    dword SpawnShot(VEC3 pos, VEC3 angles, dword extra);
    void FireShot(int shotIndex, float *targetPos);
    int SelectTarget(int shotIndex, float *outPos);
    void ApplyDamage(float damage, VEC3 pos, dword sourceId, dword targetId);
    void DistributeShots();
    dword AddTarget(dword id);

    float m_halfGravity;                    // +0x158 gravity / 2
    byte m_startEventSent;                  // +0x15C one-shot event flag
    VAPI *m_api;                            // +0x160
    SERVICE *m_service2;                    // +0x164
    SOUND_API *m_service3;                  // +0x168
    long m_explosionId;                     // +0x16C explosion_x id
    FORT_CANNON_DATA *m_worldFort;          // +0x170
    FORT_CANNON_GUN m_guns[4];              // +0x174 .. +0x223
    FORT_CANNON_PATH *m_path;               // +0x224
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
