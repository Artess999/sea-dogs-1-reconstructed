#ifndef _EXPLOSION_X_H_
#define _EXPLOSION_X_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define EXPLOSION_X_PARTICLE_COUNT 64
#define EXPLOSION_X_TEXTURE_COUNT 5
#define EXPLOSION_X_SPARK_AXIS_COUNT 3

struct EXPLOSION_X_SPARK_STATE
{
    float x;
    float y;
    float z;
    float angleX;
    float angleY;
    float angleZ;
};

struct EXPLOSION_X_MSG
{
    MESSAGE_HEAD head;
    dword reserved;
    CVECTOR pos;
};

struct EXPLOSION_X_SPARK
{
    dword Init(VAPI *api, long ownerId, long texture, CVECTOR *origin, dword effectHandle);
    void Update(float dt);
    void Draw();

    byte m_active;
    byte pad_001[3];
    float m_vx;
    float m_vy;
    float m_vz;
    char pad_010[0x28];
    long unk_38;
    float m_lifetime;
    dword m_effectHandle;
    long m_texture;
    dword m_ownerId;
    float x;
    float y;
    float z;

    union
    {
        struct
        {
            float angleX;
            float angleY;
            float angleZ;
        };

        dword out[EXPLOSION_X_SPARK_AXIS_COUNT];
    };

    VAPI *m_api;
    SERVICE *m_service;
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

    EXPLOSION_X_SPARK m_particles[EXPLOSION_X_PARTICLE_COUNT];
    byte m_active;
};

class EXPLOSION_X : public GAME_ENTITY
{
public:
    EXPLOSION_X()
    {
        m_api = 0;
        m_service = 0;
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
            free(m_groups);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_service;
    EXPLOSION_X_GROUP **m_groups;
    dword m_groupCount;
};

struct EXPLOSION_X_FX_PARTICLE
{
    float x;
    float y;
    float z;
    float lifetime;
    float age;
    float lifeFraction;
    float vx;
    float vy;
    float vz;
};

class EXPLOSION_X_ITEM
{
public:
    EXPLOSION_X_ITEM(EXPLOSION_X_MANAGER *owner);
    virtual ~EXPLOSION_X_ITEM();
    virtual dword Init(void *api, void *parent);
    virtual dword Draw();
    virtual dword Realize(float dt);

    EXPLOSION_X_MANAGER *m_owner;
    char pad_008[0x10];
    float m_spawnTimer;
    float m_spawnAccumulator;
    EXPLOSION_X_FX_PARTICLE m_particles[EXPLOSION_X_PARTICLE_COUNT];
    VAPI *m_api;
    SERVICE *m_service;
    EXPLOSION_X_SPARK_STATE *m_sparkState;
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

    EXPLOSION_X_ITEM **m_slots;
    int m_capacity;
    float m_matrix[16];
};

class EXPLOSION_X_REGISTRY
{
public:
    EXPLOSION_X_REGISTRY();
    virtual ~EXPLOSION_X_REGISTRY();

    char EnsureTextures(VAPI *api);

    long m_textures[EXPLOSION_X_TEXTURE_COUNT];
    VAPI *m_api;
};

extern EXPLOSION_X_MANAGER g_manager;
extern EXPLOSION_X_REGISTRY g_registry;

inline EXPLOSION_X_ITEM::~EXPLOSION_X_ITEM()
{
    m_owner->Remove(this);
}

#endif
