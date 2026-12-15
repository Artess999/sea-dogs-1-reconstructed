#ifndef _EXPLOSION_X_H_
#define _EXPLOSION_X_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// EXPLOSION_X.dll: a fountain-like burst entity with nested particle groups,
// spark particles and a manager of short-lived fire sprites.
//
// The vapi event entries (0xB4/0xB8/0xBC) take the interface pointer as their
// first stack argument and a printf-style format string.


struct EXPLOSION_X_VEC3
{
    float x;
    float y;
    float z;
};

// The six floats starting at a spark's x field (object +0x4C): the
// position and the three angle/offset values the spark draws with.
struct EXPLOSION_X_SPARK_STATE
{
    float x;            // +0x00 (= spark +0x4C)
    float y;            // +0x04 (= spark +0x50)
    float z;            // +0x08 (= spark +0x54)
    float m_58;         // +0x0C (= spark +0x58)
    float m_5C;         // +0x10 (= spark +0x5C)
    float m_60;         // +0x14 (= spark +0x60)
};

struct EXPLOSION_X_MSG
{
    MESSAGE_HEAD head;      // +0x00
    dword reserved;         // +0x10
    EXPLOSION_X_VEC3 pos;   // +0x14
};

class EXPLOSION_X_BASE : public Entity
{
public:
    EXPLOSION_X_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;             // +0x004
    dword m_8;              // +0x008
    dword m_flags;          // +0x00C
    long  m_handle;         // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  pad0[0x18];       // +0x01C .. +0x033
    dword m_34;             // +0x034
    char  pad1[0x4C];       // +0x038 .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  pad2[0x40];       // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  pad3[0x30];       // +0x110 .. +0x13F
    float m_value[6];       // +0x140 .. +0x157
};

// One of the 64 sparks inside a group (0x6C bytes).
struct EXPLOSION_X_SPARK
{
    dword Init(VAPI * api, long a1, long tex, EXPLOSION_X_VEC3 * origin,
               dword handle);
    void Update(float dt);
    void Draw();

    byte  m_active;         // +0x00
    byte  pad0[3];          // +0x01 .. +0x03
    float m_vx;             // +0x04
    float m_vy;             // +0x08
    float m_vz;             // +0x0C
    char  pad1[0x28];       // +0x10 .. +0x37
    long  m_38;             // +0x38
    float m_3C;             // +0x3C
    dword m_40;             // +0x40
    dword m_44;             // +0x44
    dword m_48;             // +0x48
    float x;                // +0x4C
    float y;                // +0x50
    float z;                // +0x54
    union
    {
        struct
        {
            float m_58;     // +0x58
            float m_5C;     // +0x5C
            float m_60;     // +0x60
        };
        dword out[3];       // +0x58 .. +0x63 (v36 output)
    };
    VAPI *m_api;            // +0x64
    SERVICE *m_service;     // +0x68
};

class EXPLOSION_X_REGISTRY;
class EXPLOSION_X_MANAGER;

class EXPLOSION_X_GROUP
{
public:
    EXPLOSION_X_GROUP();
    virtual ~EXPLOSION_X_GROUP() {}

    void Activate(VAPI * api, EXPLOSION_X_REGISTRY * reg,
                  EXPLOSION_X_VEC3 * origin);
    void Update(float dt);
    void Draw();

    EXPLOSION_X_SPARK m_particles[64]; // +0x004 .. +0x1B03
    byte m_active;                     // +0x1B04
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

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    VAPI *m_api;                          // +0x158
    SERVICE *m_service;                   // +0x15C
    EXPLOSION_X_GROUP **m_groups;         // +0x160
    dword m_groupCount;                   // +0x164
};

// One sprite record of the 64 in an EXPLOSION_X_ITEM (0x24 bytes).
struct EXPLOSION_X_FX_PARTICLE
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float limit;            // +0x0C
    float counter;          // +0x10
    float ratio;            // +0x14
    float vx;               // +0x18
    float vy;               // +0x1C
    float vz;               // +0x20
};

class EXPLOSION_X_ITEM
{
public:
    EXPLOSION_X_ITEM(EXPLOSION_X_MANAGER * owner);
    virtual ~EXPLOSION_X_ITEM();
    virtual dword Init(void * api, void * parent);
    virtual dword Draw();
    virtual dword Realize(float dt);

    EXPLOSION_X_MANAGER *m_owner;         // +0x004
    char  pad0[0x10];                     // +0x008 .. +0x017
    float m_timer;                        // +0x018
    float m_accum;                        // +0x01C
    EXPLOSION_X_FX_PARTICLE m_particles[64]; // +0x020 .. +0x91F
    VAPI *m_api;                          // +0x920
    SERVICE *m_service;                   // +0x924
    EXPLOSION_X_SPARK_STATE *m_parent;    // +0x928
};

class EXPLOSION_X_MANAGER
{
public:
    EXPLOSION_X_MANAGER();
    virtual void Remove(EXPLOSION_X_ITEM * item);
    virtual ~EXPLOSION_X_MANAGER();

    void Add(VAPI * api, void * parent);
    void Update(float dt);
    void Render(SERVICE * service);
    void RemoveByParent(void * parent);

    EXPLOSION_X_ITEM **m_slots;           // +0x004
    int m_count;                          // +0x008
    float m_matrix[16];                   // +0x00C .. +0x04B
};

class EXPLOSION_X_REGISTRY
{
public:
    EXPLOSION_X_REGISTRY();
    virtual ~EXPLOSION_X_REGISTRY();

    char EnsureTextures(VAPI * api);

    long m_textures[5];                   // +0x004 .. +0x017
    VAPI *m_api;                          // +0x018
};

extern EXPLOSION_X_MANAGER g_manager;
extern EXPLOSION_X_REGISTRY g_registry;

inline EXPLOSION_X_ITEM::~EXPLOSION_X_ITEM()
{
    m_owner->Remove(this);
}

#endif
