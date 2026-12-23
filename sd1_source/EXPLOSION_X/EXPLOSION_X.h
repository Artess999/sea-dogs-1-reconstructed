#ifndef _EXPLOSION_X_H_
#define _EXPLOSION_X_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// EXPLOSION_X.dll: a fountain-like burst entity with nested particle groups,
// spark particles and a manager of short-lived fire sprites.
//
// The vapi event entries (0xB4/0xB8/0xBC) take the interface pointer as their
// first stack argument and a printf-style format string.

// position and the three angle/offset values the spark draws with.
struct EXPLOSION_X_SPARK_STATE
{
    float x;       // +0x00 (= spark +0x4C)
    float y;       // +0x04 (= spark +0x50)
    float z;       // +0x08 (= spark +0x54)
    float angleX;  // +0x0C (= spark +0x58) elevation angle
    float angleY;  // +0x10 (= spark +0x5C) azimuth angle
    float angleZ;  // +0x14 (= spark +0x60) roll angle
};

struct EXPLOSION_X_MSG
{
    MESSAGE_HEAD head;  // +0x00
    dword reserved;     // +0x10
    CVECTOR pos;        // +0x14
};

class EXPLOSION_X_BASE : public Entity
{
public:
    EXPLOSION_X_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004 entity id
    dword unk_08;        // +0x008 unused
    dword m_flags;       // +0x00C object flags
    long m_handle;       // +0x010 model handle
    dword unk_14;        // +0x014 unused
    dword unk_18;        // +0x018 set to 1 by the constructor
    char pad_01C[0x18];  // +0x01C .. +0x033
    dword unk_34;        // +0x034 unused in this module
    char pad_038[0x4C];  // +0x038 .. +0x083
    dword m_matrix[16];  // +0x084 .. +0x0C3
    char pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F zeroed by the constructor
    char pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

// One of the 64 sparks inside a group (0x6C bytes).
struct EXPLOSION_X_SPARK
{
    dword Init(VAPI *api, long ownerId, long texture, CVECTOR *origin, dword effectHandle);
    void Update(float dt);
    void Draw();

    byte m_active;         // +0x00
    byte pad_001[3];       // +0x01 .. +0x03
    float m_vx;            // +0x04
    float m_vy;            // +0x08
    float m_vz;            // +0x0C
    char pad_010[0x28];    // +0x10 .. +0x37
    long unk_38;           // +0x38 set to -1 by Init, unused
    float m_lifetime;      // +0x3C remaining life in seconds
    dword m_effectHandle;  // +0x40 fountain effect handle
    dword m_texture;       // +0x44 sprite texture handle
    dword m_ownerId;       // +0x48 owner id from Init
    float x;               // +0x4C
    float y;               // +0x50
    float z;               // +0x54

    union
    {
        struct
        {
            float angleX;  // +0x58 elevation angle
            float angleY;  // +0x5C azimuth angle
            float angleZ;  // +0x60 roll angle
        };

        dword out[3];  // +0x58 .. +0x63 (v36 output)
    };

    VAPI *m_api;         // +0x64
    SERVICE *m_service;  // +0x68
};

class EXPLOSION_X_REGISTRY;
class EXPLOSION_X_MANAGER;

class EXPLOSION_X_GROUP
{
public:
    EXPLOSION_X_GROUP();

    virtual ~EXPLOSION_X_GROUP()
    {
    }

    void Activate(VAPI *api, EXPLOSION_X_REGISTRY *registry, CVECTOR *origin);
    void Update(float dt);
    void Draw();

    EXPLOSION_X_SPARK m_particles[64];  // +0x004 .. +0x1B03
    byte m_active;                      // +0x1B04
};

class EXPLOSION_X : public EXPLOSION_X_BASE
{
public:
    EXPLOSION_X()
    {
        m_groups = 0;
        m_groupCount = 0;
    }

    virtual ~EXPLOSION_X()
    {
        if (m_groups)
        {
            for (int i = 0; i < (int)m_groupCount; ++i)
            {
                if (m_groups[i])
                    delete m_groups[i];
            }
            operator delete(m_groups);
        }
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(LPBYTE pData);

    VAPI *m_api;                   // +0x158
    SERVICE *m_service;            // +0x15C
    EXPLOSION_X_GROUP **m_groups;  // +0x160
    dword m_groupCount;            // +0x164
};

// One sprite record of the 64 in an EXPLOSION_X_ITEM (0x24 bytes).
struct EXPLOSION_X_FX_PARTICLE
{
    float x;             // +0x00
    float y;             // +0x04
    float z;             // +0x08
    float lifetime;      // +0x0C
    float age;           // +0x10
    float lifeFraction;  // +0x14
    float vx;            // +0x18
    float vy;            // +0x1C
    float vz;            // +0x20
};

class EXPLOSION_X_ITEM
{
public:
    EXPLOSION_X_ITEM(EXPLOSION_X_MANAGER *owner);
    virtual ~EXPLOSION_X_ITEM();
    virtual dword Init(void *api, void *parent);
    virtual dword Draw();
    virtual dword Realize(float dt);

    EXPLOSION_X_MANAGER *m_owner;             // +0x004
    char pad_008[0x10];                       // +0x008 .. +0x017
    float m_spawnTimer;                       // +0x018 time left to spawn sprites
    float m_spawnAccumulator;                 // +0x01C fractional spawn count
    EXPLOSION_X_FX_PARTICLE m_particles[64];  // +0x020 .. +0x91F
    VAPI *m_api;                              // +0x920
    SERVICE *m_service;                       // +0x924
    EXPLOSION_X_SPARK_STATE *m_sparkState;    // +0x928
};

class EXPLOSION_X_MANAGER
{
public:
    EXPLOSION_X_MANAGER();
    virtual void Remove(EXPLOSION_X_ITEM *item);
    virtual ~EXPLOSION_X_MANAGER();

    void Add(VAPI *api, void *sparkState);
    void Update(float dt);
    void Render(SERVICE *service);
    void RemoveByParent(void *sparkState);

    EXPLOSION_X_ITEM **m_slots;  // +0x004
    int m_capacity;              // +0x008
    float m_matrix[16];          // +0x00C .. +0x04B
};

class EXPLOSION_X_REGISTRY
{
public:
    EXPLOSION_X_REGISTRY();
    virtual ~EXPLOSION_X_REGISTRY();

    char EnsureTextures(VAPI *api);

    long m_textures[5];  // +0x004 .. +0x017
    VAPI *m_api;         // +0x018
};

extern EXPLOSION_X_MANAGER g_manager;
extern EXPLOSION_X_REGISTRY g_registry;

inline EXPLOSION_X_ITEM::~EXPLOSION_X_ITEM()
{
    m_owner->Remove(this);
}

#endif
