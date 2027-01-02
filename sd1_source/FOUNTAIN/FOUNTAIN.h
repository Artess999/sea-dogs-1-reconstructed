#ifndef _FOUNTAIN_H_
#define _FOUNTAIN_H_

#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "sea_entity.h"
#include "coordinator.h"

#define FOUNTAIN_TEMPLATE_VERTEX_COUNT 25
#define FOUNTAIN_TEMPLATE_SEGMENT_VERTEX_COUNT 4
#define FOUNTAIN_TEXGROUP_COUNT 3
#define FOUNTAIN_TRIANGLE_COUNT 16

#define FOUNTAIN_NAME_COUNT 4
#define FOUNTAIN_MATRIX_ELEMENT_COUNT 16
#define FOUNTAIN_SPLASH_VERTEX_COUNT 16
#define FOUNTAIN_FAN_VERTEX_COUNT 8
#define FOUNTAIN_CENTER_VERTEX_INDEX 24
#define FOUNTAIN_ATLAS_FRAME_COUNT 16
#define FOUNTAIN_ATLAS_FRAME_STEP 0.0625f
#define FOUNTAIN_ATLAS_GRID_SIZE 4

enum FOUNTAIN_CAPACITY
{
    FOUNTAIN_INITIAL_PARTICLES = 64,
    FOUNTAIN_SPAWN_CHUNK = 16,
    FOUNTAIN_SPLASH_TRIANGLE_COUNT = 8,
    FOUNTAIN_FAN_TRIANGLE_COUNT = 8,
    FOUNTAIN_FAN_VERTEX_WITH_CENTER_COUNT = 9
};

struct FOUNTAIN_PARTICLE
{
    byte active;
    char pad_01[3];
    float x;
    float z;
    dword color;
    int type;
    float age;
    float speedScale;
    float fadeCap;

    CVECTOR colour;

    void Setup(float positionX, float positionZ, int particleType, COORDINATOR *coordinator);
    void Update(float delta, float camX, float camZ);
    float AgeClamped();
};

struct FOUNTAIN_VERTEX
{
    float x;
    float y;
    float z;
    float pad_0C;
    float pad_10;
    float pad_14;
    float u;
    float v;
    dword color;
    dword color2;
};

struct FOUNTAIN_TRI
{
    dword vertex0;
    dword vertex1;
    dword vertex2;
    long texture;
};

struct FOUNTAIN_TEXGROUP
{
    char variantCount;
    char pad_01[3];
    int frames;
    char *names[FOUNTAIN_NAME_COUNT];
    long handles[FOUNTAIN_NAME_COUNT];
};

class FOUNTAIN_MESH
{
public:
    FOUNTAIN_MESH();
    ~FOUNTAIN_MESH();

    void LoadTextures(SERVICE *renderer);
    int RandType();
    void Render(FOUNTAIN_PARTICLE *particle, SEA *sea);
    void Submit(SERVICE *renderer);

    dword m_flags;
    FOUNTAIN_VERTEX *m_verts;
    FOUNTAIN_TRI *m_pTris;
    int m_vertCount;
    int m_triCount;
    dword unk_14;
    dword unk_18;
    FOUNTAIN_TRI m_tri[FOUNTAIN_TRIANGLE_COUNT];
    FOUNTAIN_VERTEX m_template[FOUNTAIN_TEMPLATE_VERTEX_COUNT];
    FOUNTAIN_VERTEX m_work[FOUNTAIN_TEMPLATE_VERTEX_COUNT];
};

class FOUNTAIN : public Entity, public ENTITY_BASE_FIELDS
{
public:
    FOUNTAIN()
    {
        m_api = 0;
        m_soundService = 0;
        m_renderer = 0;
        m_coordinator = 0;
        m_sea = 0;
        m_particles = 0;
        m_count = FOUNTAIN_INITIAL_PARTICLES;
        m_particles = new FOUNTAIN_PARTICLE[FOUNTAIN_INITIAL_PARTICLES];
        memset(m_particles, 0, sizeof(FOUNTAIN_PARTICLE) * m_count);
    }

    virtual ~FOUNTAIN()
    {
        if (m_particles)
            delete[] m_particles;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);

    void Spawn(float x, float z);

    VAPI *m_api;
    SOUND_API *m_soundService;
    SERVICE *m_renderer;
    COORDINATOR *m_coordinator;
    SEA *m_sea;
    FOUNTAIN_PARTICLE *m_particles;
    int m_count;
    float m_matrix[FOUNTAIN_MATRIX_ELEMENT_COUNT];
};

extern FOUNTAIN_TEXGROUP g_tex1[FOUNTAIN_TEXGROUP_COUNT];
extern FOUNTAIN_TEXGROUP g_tex2[FOUNTAIN_TEXGROUP_COUNT];

#endif
